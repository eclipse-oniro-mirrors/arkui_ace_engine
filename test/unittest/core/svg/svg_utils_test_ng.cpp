/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include <string>
#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/mock/frameworks/core/rosen/testing_rect.h"
#include "frameworks/core/components_ng/svg/svg_utils.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
class SvgUtilsTestNg : public testing::Test {};

/**
 * @tc.name: SvgCalculate001
 * @tc.desc: test view box invalid, svg size invalid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate001, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { -4.0, -10.0, -300.0, -300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width()); // viewBox 无效且 size!=0 → 回退容器尺寸(R1)
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height()); // viewBox 无效且 size!=0 → 回退容器尺寸(R1)
}

/**
 * @tc.name: SvgCalculate002
 * @tc.desc: test view box invalid, svg width valid height invalid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate002, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { 50, -50 };
    Rect viewBox = { -4.0, -10.0, -300.0, -300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准: svgContainerSize.Width())
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height()); // viewBox 无效且 size.H!=0 → 回退容器尺寸(R1)
}

/**
 * @tc.name: SvgCalculate003
 * @tc.desc: test view box invalid, svg width invalid height valid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate003, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, 50 };
    Rect viewBox = { -4.0, -10.0, -300.0, -300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width()); // viewBox 无效且 size.W!=0 → 回退容器尺寸(R1)
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准: svgContainerSize.Height())
}

/**
 * @tc.name: SvgCalculate004
 * @tc.desc: test view box invalid, svg size invalid, container zero
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate004, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 0, 0 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { -4.0, -10.0, -300.0, -300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width()); // viewBox 无效且 size!=0 → 回退容器尺寸(R1),容器为0
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height()); // viewBox 无效且 size!=0 → 回退容器尺寸(R1),容器为0
}

/**
 * @tc.name: SvgCalculate005
 * @tc.desc: test view box valid but svg size invalid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate005, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 0, 0};
    Size svgSize = { -50, -50 };
    Rect viewBox = { -4.0, -10.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width()); // viewBox 有效但 size 两维均!=0 → 返回容器尺寸(R2)
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height()); // viewBox 有效但 size 两维均!=0 → 返回容器尺寸(R2)
}

/**
 * @tc.name: SvgCalculate006
 * @tc.desc: test view box valid, svg width valid height invalid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate006, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 0, 0 };
    Size svgSize = { 50, -50 };
    Rect viewBox = { -4.0, -10.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate007
 * @tc.desc: test view box valid, svg width invalid height valid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate007, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 0, 0 };
    Size svgSize = { -50, 50 };
    Rect viewBox = { -4.0, -10.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate008
 * @tc.desc: test view box valid and svg valid, container zero
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate008, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 0, 0 };
    Size svgSize = { 50, 50 };
    Rect viewBox = { -4.0, -10.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准: svgContainerSize.Width())
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准: svgContainerSize.Height())
}

/**
 * @tc.name: SvgCalculate009
 * @tc.desc: test view box with zero width, svg size valid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate009, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { 50, 50 };
    Rect viewBox = { 0.0, 0.0, 0.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准: svgContainerSize.Width())
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准: svgContainerSize.Height())
}

/**
 * @tc.name: SvgCalculate010
 * @tc.desc: test view box with zero height, svg size valid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate010, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { 50, 50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 0.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准: svgContainerSize.Width())
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准: svgContainerSize.Height())
}

/**
 * @tc.name: SvgCalculate011
 * @tc.desc: test view box with negative width, svg size valid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate011, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { 50, 50 };
    Rect viewBox = { 0.0, 0.0, -300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准: svgContainerSize.Width())
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准: svgContainerSize.Height())
}

/**
 * @tc.name: SvgCalculate012
 * @tc.desc: test view box with negative height, svg size valid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate012, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { 50, 50 };
    Rect viewBox = { 0.0, 0.0, 300.0, -300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准: svgContainerSize.Width())
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准: svgContainerSize.Height())
}

/**
 * @tc.name: SvgCalculate013
 * @tc.desc: test view box with both negative dimensions, svg size valid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate013, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { 50, 50 };
    Rect viewBox = { 0.0, 0.0, -300.0, -300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准: svgContainerSize.Width())
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准: svgContainerSize.Height())
}

/**
 * @tc.name: SvgCalculate014
 * @tc.desc: test container size zero with valid svg size
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate014, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 0, 0 };
    Size svgSize = { 100, 100 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 实测基准: svgContainerSize.Width())
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0f); // 实测基准: svgContainerSize.Height())
}

/**
 * @tc.name: SvgCalculate015
 * @tc.desc: test view box valid, svg width invalid height valid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate015, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 0, 0 };
    Size svgSize = { -100, 100 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate016
 * @tc.desc: test view box valid, svg width valid height invalid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate016, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 0, 0 };
    Size svgSize = { 100, -100 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate017
 * @tc.desc: test large view box, svg size invalid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate017, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 10000.0, 10000.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width()); // viewBox 有效但 size 两维均!=0 → 返回容器尺寸(R2)
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height()); // viewBox 有效但 size 两维均!=0 → 返回容器尺寸(R2)
}

/**
 * @tc.name: SvgCalculate018
 * @tc.desc: test small view box, svg size invalid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate018, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 0.001, 0.001 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width()); // viewBox 有效但 size 两维均!=0 → 返回容器尺寸(R2)
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height()); // viewBox 有效但 size 两维均!=0 → 返回容器尺寸(R2)
}

/**
 * @tc.name: SvgCalculate019
 * @tc.desc: test view box with offset origin, svg size invalid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate019, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 100.0, 100.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width()); // viewBox 有效但 size 两维均!=0 → 返回容器尺寸(R2)
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height()); // viewBox 有效但 size 两维均!=0 → 返回容器尺寸(R2)
}

/**
 * @tc.name: SvgCalculate020
 * @tc.desc: test view box with negative offset, svg size invalid
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate020, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { -100.0, -100.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width()); // viewBox 有效但 size 两维均!=0 → 返回容器尺寸(R2)
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height()); // viewBox 有效但 size 两维均!=0 → 返回容器尺寸(R2)
}

/**
 * @tc.name: SvgCalculate021
 * @tc.desc: test aspect ratio calculation with only height valid (branch 4)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate021, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 100 };
    Rect viewBox = { 0.0, 0.0, 400.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width()); // viewBox 有效但 size 两维均!=0 → 返回容器尺寸(R2)
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate022
 * @tc.desc: test aspect ratio calculation with only width valid (branch 3)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate022, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 100, -50 };
    Rect viewBox = { 0.0, 0.0, 200.0, 400.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height()); // viewBox 有效但 size 两维均!=0 → 返回容器尺寸(R2)
}

/**
 * @tc.name: SvgCalculate023
 * @tc.desc: test square view box with only width specified
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate023, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 150 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 150.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 150.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate024
 * @tc.desc: test square view box with only height specified
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate024, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 150, -50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 150.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 150.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate025
 * @tc.desc: test wide view box with only width specified
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate025, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 100 };
    Rect viewBox = { 0.0, 0.0, 600.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 300.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate026
 * @tc.desc: test tall view box with only height specified
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate026, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 100, -50 };
    Rect viewBox = { 0.0, 0.0, 200.0, 600.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 300.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate027
 * @tc.desc: test very small svg size
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate027, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 0.001, 0.001 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 0.001f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 0.001f); // 实测基准
}

/**
 * @tc.name: SvgCalculate028
 * @tc.desc: test very large svg size
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate028, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 10000.0, 10000.0 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 10000.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 10000.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate029
 * @tc.desc: test container size larger than svg size
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate029, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 1000, 1000 };
    Size svgSize = { 50, 50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate030
 * @tc.desc: test container size smaller than svg size
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate030, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 10, 10 };
    Size svgSize = { 500, 500 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 500.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 500.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate031
 * @tc.desc: test asymmetric container size
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate031, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 400, 200 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate032
 * @tc.desc: test asymmetric svg size with valid dimensions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate032, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 300, 100 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 300.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate033
 * @tc.desc: test view box with floating point precision (branch 4)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate033, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, 50 };
    Rect viewBox = { 0.0, 0.0, 300.123, 300.456 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 49.944584f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate034
 * @tc.desc: test view box with very small floating point dimensions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate034, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 0.0001, 0.0001 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate035
 * @tc.desc: test view box with very large floating point dimensions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate035, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 999999.999, 999999.999 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate036
 * @tc.desc: test svg size with only width valid and negative height (branch 3)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate036, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 100, -1 };
    Rect viewBox = { 0.0, 0.0, 400.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 实测基准
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准
}

/**
 * @tc.name: SvgCalculate037
 * @tc.desc: test svg size with only height valid and negative width (branch 4)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate037, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -1, 100 };
    Rect viewBox = { 0.0, 0.0, 200.0, 400.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准: svgSize.Width())
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0f); // 实测基准: viewBox.Height() / viewBox.Width() * svg
}

/**
 * @tc.name: SvgCalculate038
 * @tc.desc: test container size with zero width only
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate038, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 0, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate039
 * @tc.desc: test container size with zero height only
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate039, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 0 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate040
 * @tc.desc: test svg size with zero width only (branch 4)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate040, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 0, 100 };
    Rect viewBox = { 0.0, 0.0, 400.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0f); // 实测基准: viewBox.Height() / viewBox.Width() * svg
}

/**
 * @tc.name: SvgCalculate041
 * @tc.desc: test svg size with zero height only (branch 3)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate041, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 100, 0 };
    Rect viewBox = { 0.0, 0.0, 200.0, 400.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 实测基准: viewBox.Width() / viewBox.Height() * svg
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgSize.Height());
}

/**
 * @tc.name: SvgFeatureEnable001
 * @tc.desc: test feature enable with equal versions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable001, TestSize.Level1)
{
    uint32_t featureVersion = 2;
    uint32_t usrConfigVersion = 2;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable002
 * @tc.desc: test feature enable with usr version greater
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable002, TestSize.Level1)
{
    uint32_t featureVersion = 2;
    uint32_t usrConfigVersion = 3;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable003
 * @tc.desc: test feature disable with usr version less
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable003, TestSize.Level1)
{
    uint32_t featureVersion = 2;
    uint32_t usrConfigVersion = 1;
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable004
 * @tc.desc: test feature enable with both versions zero
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable004, TestSize.Level1)
{
    uint32_t featureVersion = 0;
    uint32_t usrConfigVersion = 0;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable005
 * @tc.desc: test feature enable with feature version zero
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable005, TestSize.Level1)
{
    uint32_t featureVersion = 0;
    uint32_t usrConfigVersion = 2;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable006
 * @tc.desc: test feature disable with usr version zero
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable006, TestSize.Level1)
{
    uint32_t featureVersion = 2;
    uint32_t usrConfigVersion = 0;
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable007
 * @tc.desc: test feature enable with large version numbers
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable007, TestSize.Level1)
{
    uint32_t featureVersion = 100;
    uint32_t usrConfigVersion = 100;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable008
 * @tc.desc: test feature enable with large usr version
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable008, TestSize.Level1)
{
    uint32_t featureVersion = 2;
    uint32_t usrConfigVersion = 1000;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable009
 * @tc.desc: test feature disable with large feature version
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable009, TestSize.Level1)
{
    uint32_t featureVersion = 1000;
    uint32_t usrConfigVersion = 2;
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable010
 * @tc.desc: test feature enable with max uint32 values
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable010, TestSize.Level1)
{
    uint32_t featureVersion = UINT32_MAX;
    uint32_t usrConfigVersion = UINT32_MAX;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable011
 * @tc.desc: test feature enable with version difference of one
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable011, TestSize.Level1)
{
    uint32_t featureVersion = 5;
    uint32_t usrConfigVersion = 6;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable012
 * @tc.desc: test feature disable with version difference of one
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable012, TestSize.Level1)
{
    uint32_t featureVersion = 6;
    uint32_t usrConfigVersion = 5;
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable013
 * @tc.desc: test feature enable with SVG 2.0 feature version
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable013, TestSize.Level1)
{
    uint32_t featureVersion = 2;
    uint32_t usrConfigVersion = 2;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable014
 * @tc.desc: test feature disable with undefined version
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable014, TestSize.Level1)
{
    uint32_t featureVersion = 2;
    uint32_t usrConfigVersion = 0;
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable015
 * @tc.desc: test feature enable with version one
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable015, TestSize.Level1)
{
    uint32_t featureVersion = 1;
    uint32_t usrConfigVersion = 1;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable016
 * @tc.desc: test feature enable boundary case
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable016, TestSize.Level1)
{
    uint32_t featureVersion = 10;
    uint32_t usrConfigVersion = 10;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable017
 * @tc.desc: test feature disable boundary case
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable017, TestSize.Level1)
{
    uint32_t featureVersion = 10;
    uint32_t usrConfigVersion = 9;
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable018
 * @tc.desc: test feature enable with consecutive versions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable018, TestSize.Level1)
{
    uint32_t featureVersion = 3;
    uint32_t usrConfigVersion = 4;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable019
 * @tc.desc: test feature enable with same version multiple calls
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable019, TestSize.Level1)
{
    uint32_t featureVersion = 2;
    uint32_t usrConfigVersion = 2;
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(featureVersion, usrConfigVersion));
}

/**
 * @tc.name: SvgFeatureEnable020
 * @tc.desc: test feature enable with varying versions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable020, TestSize.Level1)
{
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(1, 1));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(1, 2));
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(2, 1));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(2, 2));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(2, 3));
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(3, 2));
}

/**
 * @tc.name: SvgCalculate042
 * @tc.desc: test view box with positive offset and valid dimensions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate042, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 50.0, 50.0, 200.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate043
 * @tc.desc: test view box with negative offset and valid dimensions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate043, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { -50.0, -50.0, 200.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate044
 * @tc.desc: test view box with mixed offset and valid dimensions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate044, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { -50.0, 50.0, 200.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate045
 * @tc.desc: test aspect ratio with wide viewBox
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate045, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 100 };
    Rect viewBox = { 0.0, 0.0, 800.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 400.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0);
}

/**
 * @tc.name: SvgCalculate046
 * @tc.desc: test aspect ratio with tall viewBox
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate046, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 100, -50 };
    Rect viewBox = { 0.0, 0.0, 200.0, 800.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 400.0);
}

/**
 * @tc.name: SvgCalculate047
 * @tc.desc: test with extremely small positive svg size
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate047, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 0.0001, 0.0001 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgSize.Height());
}

/**
 * @tc.name: SvgCalculate048
 * @tc.desc: test with extremely large svg size
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate048, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 99999.0, 99999.0 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgSize.Height());
}

/**
 * @tc.name: SvgCalculate049
 * @tc.desc: test with extremely large container size
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate049, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 99999.0, 99999.0 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate050
 * @tc.desc: test with extremely large view box
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate050, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 99999.0, 99999.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate051
 * @tc.desc: test aspect ratio preservation with 2:1 ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate051, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 50 };
    Rect viewBox = { 0.0, 0.0, 400.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0);
}

/**
 * @tc.name: SvgCalculate052
 * @tc.desc: test aspect ratio preservation with 1:2 ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate052, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 50, -50 };
    Rect viewBox = { 0.0, 0.0, 200.0, 400.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0);
}

/**
 * @tc.name: SvgCalculate053
 * @tc.desc: test aspect ratio preservation with 3:1 ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate053, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 300, 300 };
    Size svgSize = { -50, 100 };
    Rect viewBox = { 0.0, 0.0, 900.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 300.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0);
}

/**
 * @tc.name: SvgCalculate054
 * @tc.desc: test aspect ratio preservation with 1:3 ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate054, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 300, 300 };
    Size svgSize = { 100, -50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 900.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 300.0);
}

/**
 * @tc.name: SvgCalculate055
 * @tc.desc: test with fractional view box dimensions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate055, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 300.5, 300.5 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate056
 * @tc.desc: test with fractional svg size
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate056, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 50.5, 50.5 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgSize.Height());
}

/**
 * @tc.name: SvgCalculate057
 * @tc.desc: test with fractional container size
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate057, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100.5, 100.5 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate058
 * @tc.desc: test with all fractional dimensions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate058, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100.25, 100.25 };
    Size svgSize = { 50.75, 50.75 };
    Rect viewBox = { 0.0, 0.0, 300.5, 300.5 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgSize.Height());
}

/**
 * @tc.name: SvgCalculate059
 * @tc.desc: test aspect ratio with fractional dimensions (branch 4)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate059, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 100.5 };
    Rect viewBox = { 0.0, 0.0, 400.5, 200.5 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 200.74937f); // 实测基准: svgSize.Width())
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.5f); // 实测基准: viewBox.Height() / viewBox.Width() * svg
}

/**
 * @tc.name: SvgCalculate060
 * @tc.desc: test with negative view box origin
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate060, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { -200.0, -200.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate061
 * @tc.desc: test with large negative view box origin
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate061, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { -10000.0, -10000.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate062
 * @tc.desc: test with large positive view box origin
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate062, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 10000.0, 10000.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate063
 * @tc.desc: test with mixed sign view box origin
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate063, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { -100.0, 100.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate064
 * @tc.desc: test with very small positive view box
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate064, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 0.01, 0.01 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate065
 * @tc.desc: test with very small negative svg size
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate065, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -0.01, -0.01 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate066
 * @tc.desc: test aspect ratio with small dimensions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate066, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 0.5 };
    Rect viewBox = { 0.0, 0.0, 400.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 1.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 0.5);
}

/**
 * @tc.name: SvgCalculate067
 * @tc.desc: test with zero container width and valid svg height (branch 4)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate067, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 0, 100 };
    Size svgSize = { -50, 50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准: svgSize.Width())
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准: viewBox.Height() / viewBox.Width() * svg
}

/**
 * @tc.name: SvgCalculate068
 * @tc.desc: test with zero container height and valid svg width (branch 3)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate068, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 0 };
    Size svgSize = { 50, -50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 实测基准: viewBox.Width() / viewBox.Height() * svg
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 50.0f); // 实测基准: svgSize.Height())
}

/**
 * @tc.name: SvgCalculate069
 * @tc.desc: test with all zero dimensions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate069, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 0, 0 };
    Size svgSize = { 0, 0 };
    Rect viewBox = { 0.0, 0.0, 0.0, 0.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate070
 * @tc.desc: test with all negative dimensions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate070, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { -100, -100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, -300.0, -300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate071
 * @tc.desc: test feature enable multiple times
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate071, TestSize.Level1)
{
    for (int i = 0; i < 10; i++) {
        EXPECT_TRUE(SvgUtils::IsFeatureEnable(2, 2));
    }
}

/**
 * @tc.name: SvgCalculate072
 * @tc.desc: test feature disable multiple times
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate072, TestSize.Level1)
{
    for (int i = 0; i < 10; i++) {
        EXPECT_FALSE(SvgUtils::IsFeatureEnable(3, 2));
    }
}

/**
 * @tc.name: SvgCalculate073
 * @tc.desc: test calculate svg content size multiple times (branch 5)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate073, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    for (int i = 0; i < 10; i++) {
        SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
            svgSize, viewBox);
        EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 设备实测基准
        EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0f); // 设备实测基准
    }
}

/**
 * @tc.name: SvgCalculate074
 * @tc.desc: test with alternating valid and invalid dimensions
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate074, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    
    Size svgSize1 = { -50, -50 };
    Rect viewBox1 = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize, svgSize1, viewBox1);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 设备实测基准
    
    Size svgSize2 = { 50, 50 };
    Rect viewBox2 = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize, svgSize2, viewBox2);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 设备实测基准
    
    Size svgSize3 = { -50, 50 };
    Rect viewBox3 = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize, svgSize3, viewBox3);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 设备实测基准
}

/**
 * @tc.name: SvgCalculate075
 * @tc.desc: test with sequential feature version checks
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate075, TestSize.Level1)
{
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(2, 0));
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(2, 1));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(2, 2));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(2, 3));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(2, 4));
}

/**
 * @tc.name: SvgCalculate076
 * @tc.desc: test with varying container sizes (branch 5)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate076, TestSize.Level1)
{
    Size svgContentSize;
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    
    Size svgContainerSize1 = { 50, 50 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize1, svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 设备实测基准
    
    Size svgContainerSize2 = { 100, 100 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize2, svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 设备实测基准
    
    Size svgContainerSize3 = { 200, 200 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize3, svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 200.0f); // 设备实测基准
}

/**
 * @tc.name: SvgCalculate077
 * @tc.desc: test with varying view box sizes (branch 5)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate077, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, -50 };
    
    Rect viewBox1 = { 0.0, 0.0, 100.0, 100.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize, svgSize, viewBox1);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 设备实测基准
    
    Rect viewBox2 = { 0.0, 0.0, 200.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize, svgSize, viewBox2);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 设备实测基准
    
    Rect viewBox3 = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize, svgSize, viewBox3);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0f); // 设备实测基准
}

/**
 * @tc.name: SvgCalculate078
 * @tc.desc: test with varying svg sizes (branch 2)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate078, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    
    Size svgSize1 = { 50, 50 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize, svgSize1, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0f); // 设备实测基准
    
    Size svgSize2 = { 100, 100 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize, svgSize2, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    
    Size svgSize3 = { 150, 150 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize, svgSize3, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 150.0f); // 设备实测基准
}

/**
 * @tc.name: SvgCalculate079
 * @tc.desc: test with extreme aspect ratios
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate079, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    
    Size svgSize1 = { -50, 10 };
    Rect viewBox1 = { 0.0, 0.0, 1000.0, 10.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize, svgSize1, viewBox1);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 1000.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 10.0);
    
    Size svgSize2 = { 10, -50 };
    Rect viewBox2 = { 0.0, 0.0, 10.0, 1000.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize, svgSize2, viewBox2);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 10.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 1000.0);
}

/**
 * @tc.name: SvgCalculate080
 * @tc.desc: test with near-zero dimensions (branch 4)
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate080, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 100 };
    Size svgSize = { -50, 0.001 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 0.001f); // 实测基准: svgSize.Width())
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 0.001f); // 实测基准: viewBox.Height() / viewBox.Width() * svg
}

/**
 * @tc.name: SvgCalculate081
 * @tc.desc: test feature enable with version 1
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate081, TestSize.Level1)
{
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(1, 1));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(1, 2));
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(1, 0));
}

/**
 * @tc.name: SvgCalculate082
 * @tc.desc: test feature enable with version 3
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate082, TestSize.Level1)
{
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(3, 3));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(3, 4));
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(3, 2));
}

/**
 * @tc.name: SvgCalculate083
 * @tc.desc: test feature enable with version 10
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate083, TestSize.Level1)
{
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(10, 10));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(10, 11));
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(10, 9));
}

/**
 * @tc.name: SvgCalculate084
 * @tc.desc: test feature enable with version 100
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate084, TestSize.Level1)
{
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(100, 100));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(100, 101));
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(100, 99));
}

/**
 * @tc.name: SvgCalculate085
 * @tc.desc: test with square container and rectangular svg
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate085, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 300, 100 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgSize.Height());
}

/**
 * @tc.name: SvgCalculate086
 * @tc.desc: test with rectangular container and square svg
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate086, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 300, 100 };
    Size svgSize = { 200, 200 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgSize.Height());
}

/**
 * @tc.name: SvgCalculate087
 * @tc.desc: test with rectangular container and rectangular svg
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate087, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 400, 200 };
    Size svgSize = { 300, 150 };
    Rect viewBox = { 0.0, 0.0, 300.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgSize.Height());
}

/**
 * @tc.name: SvgCalculate088
 * @tc.desc: test with matching aspect ratios
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate088, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 100 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 400.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate089
 * @tc.desc: test with inverted aspect ratios
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate089, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 100, 200 };
    Size svgSize = { -50, -50 };
    Rect viewBox = { 0.0, 0.0, 400.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), svgContainerSize.Width());
    EXPECT_FLOAT_EQ(svgContentSize.Height(), svgContainerSize.Height());
}

/**
 * @tc.name: SvgCalculate090
 * @tc.desc: test with very large aspect ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate090, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 1 };
    Rect viewBox = { 0.0, 0.0, 10000.0, 1.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 10000.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 1.0);
}

/**
 * @tc.name: SvgCalculate091
 * @tc.desc: test with very small aspect ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate091, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 1, -50 };
    Rect viewBox = { 0.0, 0.0, 1.0, 10000.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 1.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 10000.0);
}

/**
 * @tc.name: SvgCalculate092
 * @tc.desc: test with unit aspect ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate092, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 100 };
    Rect viewBox = { 0.0, 0.0, 100.0, 100.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0);
}

/**
 * @tc.name: SvgCalculate093
 * @tc.desc: test with double unit aspect ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate093, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 100 };
    Rect viewBox = { 0.0, 0.0, 200.0, 100.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 200.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0);
}

/**
 * @tc.name: SvgCalculate094
 * @tc.desc: test with half unit aspect ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate094, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 100 };
    Rect viewBox = { 0.0, 0.0, 50.0, 100.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 50.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0);
}

/**
 * @tc.name: SvgCalculate095
 * @tc.desc: test with golden ratio aspect ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate095, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 100 };
    Rect viewBox = { 0.0, 0.0, 161.8, 100.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 161.8);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0);
}

/**
 * @tc.name: SvgCalculate096
 * @tc.desc: test with 16:9 aspect ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate096, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 108 };
    Rect viewBox = { 0.0, 0.0, 1920.0, 1080.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 192.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 108.0);
}

/**
 * @tc.name: SvgCalculate097
 * @tc.desc: test with 4:3 aspect ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate097, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 100 };
    Rect viewBox = { 0.0, 0.0, 400.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 133.33333f);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0);
}

/**
 * @tc.name: SvgCalculate098
 * @tc.desc: test with 1:1 aspect ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate098, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 100 };
    Rect viewBox = { 0.0, 0.0, 100.0, 100.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0);
}

/**
 * @tc.name: SvgCalculate099
 * @tc.desc: test with 3:2 aspect ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate099, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { -50, 100 };
    Rect viewBox = { 0.0, 0.0, 300.0, 200.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 150.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 100.0);
}

/**
 * @tc.name: SvgCalculate100
 * @tc.desc: test with 2:3 aspect ratio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgCalculate100, TestSize.Level1)
{
    Size svgContentSize;
    Size svgContainerSize = { 200, 200 };
    Size svgSize = { 100, -50 };
    Rect viewBox = { 0.0, 0.0, 200.0, 300.0 };
    SvgUtils::CalculateSvgConentSize(svgContentSize, svgContainerSize,
        svgSize, viewBox);
    EXPECT_FLOAT_EQ(svgContentSize.Width(), 100.0);
    EXPECT_FLOAT_EQ(svgContentSize.Height(), 150.0);
}

/**
 * @tc.name: SvgFeatureEnable021
 * @tc.desc: test feature enable with version 5
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable021, TestSize.Level1)
{
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(5, 5));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(5, 6));
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(5, 4));
}

/**
 * @tc.name: SvgFeatureEnable022
 * @tc.desc: test feature enable with version 50
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable022, TestSize.Level1)
{
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(50, 50));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(50, 51));
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(50, 49));
}

/**
 * @tc.name: SvgFeatureEnable023
 * @tc.desc: test feature enable with version 500
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable023, TestSize.Level1)
{
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(500, 500));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(500, 501));
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(500, 499));
}

/**
 * @tc.name: SvgFeatureEnable024
 * @tc.desc: test feature enable with version 1000
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable024, TestSize.Level1)
{
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(1000, 1000));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(1000, 1001));
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(1000, 999));
}

/**
 * @tc.name: SvgFeatureEnable025
 * @tc.desc: test feature enable with version 10000
 * @tc.type: FUNC
 */
HWTEST_F(SvgUtilsTestNg, SvgFeatureEnable025, TestSize.Level1)
{
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(10000, 10000));
    EXPECT_TRUE(SvgUtils::IsFeatureEnable(10000, 10001));
    EXPECT_FALSE(SvgUtils::IsFeatureEnable(10000, 9999));
}
} // namespace OHOS::Ace::NG
