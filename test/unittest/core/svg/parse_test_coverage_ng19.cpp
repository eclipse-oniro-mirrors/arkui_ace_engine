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

#include <string>

#include "gtest/gtest.h"

#include "test/unittest/core/pattern/test_ng.h"
#include "include/core/SkStream.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "base/memory/ace_type.h"
#include "core/components/common/layout/constants.h"
#include "core/components/common/properties/color.h"
#include "core/components/common/properties/gradient.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/svg/parse/svg_node.h"
#include "core/components_ng/svg/parse/svg_defs.h"
#include "core/components_ng/svg/parse/svg_filter.h"
#include "core/components_ng/svg/parse/svg_fe.h"
#include "core/components_ng/svg/parse/svg_fe_flood.h"
#include "core/components_ng/svg/parse/svg_fe_color_matrix.h"
#include "core/components_ng/svg/parse/svg_animation.h"
#include "core/components_ng/svg/parse/svg_attributes_parser.h"
#include "core/components_ng/svg/parse/svg_svg.h"
#include "core/components_ng/svg/parse/svg_use.h"
#include "core/components_ng/svg/parse/svg_g.h"
#include "core/components_ng/svg/parse/svg_polygon.h"
#include "core/components_ng/svg/parse/svg_graphic.h"
#include "core/components_ng/svg/parse/svg_clip_path.h"
#include "core/components_ng/svg/parse/svg_gradient.h"
#include "core/components_ng/svg/parse/svg_pattern.h"
#include "core/components_ng/svg/parse/svg_mask.h"
#include "core/components_ng/svg/parse/svg_path.h"
#include "core/components_ng/svg/parse/svg_stop.h"
#include "core/components_ng/svg/parse/svg_rect.h"
#include "core/components_ng/svg/parse/svg_circle.h"
#include "core/components_ng/svg/parse/svg_line.h"
#include "core/components_ng/svg/parse/svg_ellipse.h"
#include "core/components_ng/svg/parse/svg_image.h"
#include "core/components_ng/svg/parse/svg_style.h"
#include "core/components_ng/svg/parse/svg_transform.h"
#include "core/components_ng/svg/parse/svg_linear_gradient.h"
#include "core/components_ng/svg/parse/svg_radial_gradient.h"
#include "core/components_ng/svg/svg_dom.h"
#include "core/components_ng/svg/svg_context.h"
#include "core/image/image_source_info.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
using namespace OHOS::Ace::Testing;

namespace {
} // namespace

class ParseCoverageNg19 : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockContainer::SetUp();
    }
    static void TearDownTestSuite()
    {
        MockContainer::TearDown();
    }
};


/**
 * @tc.name: SvgAttrParserPEndErrnoNg19_001
 * @tc.desc: Test StringToDimensionWithUnitSvg with edge cases
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg19, SvgAttrParserPEndErrnoNg19_001, TestSize.Level1)
{
    {
        Dimension dim(99.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("abc", dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }

    {
        Dimension dim(88.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("auto", dim);
        EXPECT_NEAR(dim.Value(), 88.0, 0.01);
    }

    {
        Dimension dim(0.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("50%", dim);
        EXPECT_NEAR(dim.Value(), 0.5, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PERCENT);
    }

    {
        Dimension dim(0.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("100px", dim);
        EXPECT_NEAR(dim.Value(), 100.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PX);
    }

    {
        Dimension dim(0.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("42", dim);
        EXPECT_NEAR(dim.Value(), 42.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PX);
    }

    {
        Dimension dim(77.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("10em", dim);
        EXPECT_NEAR(dim.Value(), 77.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserRgbaVariantsNg19_001
 * @tc.desc: Test CheckColorAlpha with rgba format variants
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg19, SvgAttrParserRgbaVariantsNg19_001, TestSize.Level1)
{
    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(255,128,64,0.5)", result);
        EXPECT_TRUE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(12345,64,32,0.5)", result);
        EXPECT_FALSE(ok);
    }

    {
        Color result;
        std::string longAlpha = "rgba(255,128,64,";
        for (int i = 0; i < 310; i++) {
            longAlpha += "1";
        }
        longAlpha += ")";
        bool ok = SvgAttributesParser::CheckColorAlpha(longAlpha, result);
        EXPECT_FALSE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("not_rgba", result);
        EXPECT_FALSE(ok);
    }
}

/**
 * @tc.name: SvgAttrParserGetTransformOriginNg19_001
 * @tc.desc: Test GetTransformOrigin with various parameter counts
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg19, SvgAttrParserGetTransformOriginNg19_001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformOrigin("");
        EXPECT_NEAR(result.first.Value(), 0.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 0.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("50px");
        EXPECT_NEAR(result.first.Value(), 50.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("50px 30px");
        EXPECT_NEAR(result.first.Value(), 50.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 30.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("50px 30px 10px");
        EXPECT_NEAR(result.first.Value(), 50.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 30.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserBracketMismatchNg19_001
 * @tc.desc: Test GetTransformInfo with unbalanced brackets
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg19, SvgAttrParserBracketMismatchNg19_001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("scale(2))");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("");
        EXPECT_TRUE(result.empty());
    }
}

} // namespace OHOS::Ace::NG
