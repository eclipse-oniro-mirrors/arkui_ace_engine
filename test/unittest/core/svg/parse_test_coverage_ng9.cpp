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
#include "core/components_ng/svg/svg_dom.h"
#include "core/components_ng/svg/svg_context.h"
#include "core/image/image_source_info.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
using namespace OHOS::Ace::Testing;

namespace {
} // namespace

class ParseCoverageNg9 : public testing::Test {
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
 * @tc.name: SvgAttrParserStringToDimension001
 * @tc.desc: Test StringToDimensionWithUnitSvg with various formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserStringToDimension001, TestSize.Level1)
{
    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("auto", dim);
        EXPECT_NEAR(dim.Value(), 0.0, 0.01);
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("abc", dim);
        EXPECT_NEAR(dim.Value(), 0.0, 0.01);
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("50%", dim);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PERCENT);
        EXPECT_NEAR(dim.Value(), 0.5, 0.01); // 50/100
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("100px", dim);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PX);
        EXPECT_NEAR(dim.Value(), 100.0, 0.01);
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("50vp", dim);
        EXPECT_EQ(dim.Unit(), DimensionUnit::VP);
        EXPECT_NEAR(dim.Value(), 50.0, 0.01);
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("20fp", dim);
        EXPECT_EQ(dim.Unit(), DimensionUnit::FP);
        EXPECT_NEAR(dim.Value(), 20.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserStringToDimension001P2
 * @tc.desc: Test StringToDimensionWithUnitSvg with lpx, unitless and unsupported units
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserStringToDimension001P2, TestSize.Level1)
{
    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("200lpx", dim);
        EXPECT_EQ(dim.Unit(), DimensionUnit::LPX);
        EXPECT_NEAR(dim.Value(), 200.0, 0.01);
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("75", dim);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PX);
        EXPECT_NEAR(dim.Value(), 75.0, 0.01);
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("50em", dim);
        EXPECT_NEAR(dim.Value(), 0.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserGetTransformOrigin001
 * @tc.desc: Test GetTransformOrigin with various parameter counts
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserGetTransformOrigin001, TestSize.Level1)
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
        auto result = SvgAttributesParser::GetTransformOrigin("50px 60px");
        EXPECT_NEAR(result.first.Value(), 50.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 60.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("50px 60px 10px");
        EXPECT_NEAR(result.first.Value(), 50.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 60.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("50% 50%");
        EXPECT_NEAR(result.first.Value(), 0.5, 0.01);
        EXPECT_NEAR(result.second.Value(), 0.5, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserGetTransformInfo001
 * @tc.desc: Test GetTransformInfo with various transform strings
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserGetTransformInfo001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("   ");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("invalid(10,20)");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate()");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("(10,20)");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20)");
        EXPECT_EQ(result.size(), 1u);
        if (!result.empty()) {
            EXPECT_EQ(result[0].funcType, "translate");
        }
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("rotate(45)");
        EXPECT_EQ(result.size(), 1u);
    }
}

/**
 * @tc.name: SvgAttrParserGetTransformInfo001P2
 * @tc.desc: Test GetTransformInfo with scale/skew/matrix and combined transform strings
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserGetTransformInfo001P2, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("scale(2)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("skewX(30)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("skewY(30)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("matrix(1,0,0,1,0,0)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20) rotate(45)");
        EXPECT_EQ(result.size(), 2u);
    }
}

/**
 * @tc.name: SvgAttrParserIsBalanced001
 * @tc.desc: Test IsBalanced with various bracket patterns
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserIsBalanced001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20))");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20");
        EXPECT_TRUE(result.empty());
    }
}

/**
 * @tc.name: SvgAttrParserConvertParamToDouble001
 * @tc.desc: Test ConvertParamToDouble with various inputs
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserConvertParamToDouble001, TestSize.Level1)
{
    {
        std::vector<std::string> params = {""};
        std::vector<double> result;
        auto transformResult = SvgAttributesParser::GetTransformInfo("translate()");
        EXPECT_TRUE(transformResult.empty());
    }

    {
        auto transformResult = SvgAttributesParser::GetTransformInfo("translate(50%)");
        EXPECT_TRUE(transformResult.empty());
    }

    {
        auto transformResult = SvgAttributesParser::GetTransformInfo("translate(10,20)");
        EXPECT_EQ(transformResult.size(), 1u);
        if (!transformResult.empty()) {
            EXPECT_EQ(transformResult[0].paramVec.size(), 2u);
        }
    }

    {
        auto transformResult = SvgAttributesParser::GetTransformInfo("translate(10 20)");
        EXPECT_EQ(transformResult.size(), 1u);
    }
}

/**
 * @tc.name: SvgAttrParserComputeScale001
 * @tc.desc: Test ComputeScale with various preserveAspectRatio settings
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserComputeScale001, TestSize.Level1)
{
    {
        Size viewBox(0, 0); // invalid
        Size viewPort(100, 100);
        SvgPreserveAspectRatio par;
        float scaleX = 0, scaleY = 0;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 0.0f, 0.01);
        EXPECT_NEAR(scaleY, 0.0f, 0.01);
    }

    {
        Size viewBox(50, 50);
        Size viewPort(100, 100);
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_NONE;
        float scaleX = 0, scaleY = 0;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 2.0f, 0.01);
        EXPECT_NEAR(scaleY, 2.0f, 0.01);
    }

    {
        Size viewBox(50, 50);
        Size viewPort(100, 200);
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_XMID_YMID;
        par.meetOrSlice = SvgMeetOrSlice::SLICE;
        float scaleX = 0, scaleY = 0;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 4.0f, 0.01);
        EXPECT_NEAR(scaleY, 4.0f, 0.01); // scaleY = scaleX
    }

    {
        Size viewBox(50, 50);
        Size viewPort(100, 200);
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_XMID_YMID;
        par.meetOrSlice = SvgMeetOrSlice::MEET;
        float scaleX = 0, scaleY = 0;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 2.0f, 0.01);
        EXPECT_NEAR(scaleY, 2.0f, 0.01); // scaleY = scaleX
    }
}

/**
 * @tc.name: SvgAttrParserComputeTranslate001
 * @tc.desc: Test ComputeTranslate with all SvgAlign values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserComputeTranslate001, TestSize.Level1)
{
    Size viewBox(50, 50);
    Size viewPort(100, 100);
    float scaleX = 2.0f;
    float scaleY = 2.0f;

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMIN_YMIN, tx, ty);
        EXPECT_NEAR(tx, 0.0f, 0.01);
        EXPECT_NEAR(ty, 0.0f, 0.01);
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMIN_YMID, tx, ty);
        EXPECT_NEAR(tx, 0.0f, 0.01);
        EXPECT_NEAR(ty, 0.0f, 0.01); // (100-50*2)*0.5 = 0
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMIN_YMAX, tx, ty);
        EXPECT_NEAR(tx, 0.0f, 0.01);
        EXPECT_NEAR(ty, 0.0f, 0.01); // 100-50*2 = 0
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMID_YMIN, tx, ty);
        EXPECT_NEAR(tx, 0.0f, 0.01);
        EXPECT_NEAR(ty, 0.0f, 0.01);
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMID_YMAX, tx, ty);
        EXPECT_NEAR(tx, 0.0f, 0.01);
        EXPECT_NEAR(ty, 0.0f, 0.01);
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMAX_YMIN, tx, ty);
        EXPECT_NEAR(tx, 0.0f, 0.01);
        EXPECT_NEAR(ty, 0.0f, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserComputeTranslate001P2
 * @tc.desc: Test ComputeTranslate with remaining SvgAlign values and offset viewBox
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserComputeTranslate001P2, TestSize.Level1)
{
    Size viewBox(50, 50);
    Size viewPort(100, 100);
    float scaleX = 2.0f;
    float scaleY = 2.0f;

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMAX_YMID, tx, ty);
        EXPECT_NEAR(tx, 0.0f, 0.01);
        EXPECT_NEAR(ty, 0.0f, 0.01);
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMAX_YMAX, tx, ty);
        EXPECT_NEAR(tx, 0.0f, 0.01);
        EXPECT_NEAR(ty, 0.0f, 0.01);
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMID_YMID, tx, ty);
        EXPECT_NEAR(tx, 0.0f, 0.01);
        EXPECT_NEAR(ty, 0.0f, 0.01);
    }

    {
        Size vb(30, 30);
        Size vp(100, 100);
        float sx = 2.0f;
        float sy = 2.0f;
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(vb, vp, sx, sy, SvgAlign::ALIGN_XMAX_YMAX, tx, ty);
        EXPECT_NEAR(tx, 40.0f, 0.01);
        EXPECT_NEAR(ty, 40.0f, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserParseAlignAndMeetOrSlice001
 * @tc.desc: Test ParseSvgAlign and ParseSvgMeetOrSlice
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserParseAlignAndMeetOrSlice001, TestSize.Level1)
{
    {
        EXPECT_EQ(SvgAttributesParser::ParseSvgAlign("xMinYMin"), SvgAlign::ALIGN_XMIN_YMIN);
        EXPECT_EQ(SvgAttributesParser::ParseSvgAlign("xMinYMid"), SvgAlign::ALIGN_XMIN_YMID);
        EXPECT_EQ(SvgAttributesParser::ParseSvgAlign("xMinYMax"), SvgAlign::ALIGN_XMIN_YMAX);
        EXPECT_EQ(SvgAttributesParser::ParseSvgAlign("xMidYMin"), SvgAlign::ALIGN_XMID_YMIN);
        EXPECT_EQ(SvgAttributesParser::ParseSvgAlign("xMidYMid"), SvgAlign::ALIGN_XMID_YMID);
        EXPECT_EQ(SvgAttributesParser::ParseSvgAlign("xMidYMax"), SvgAlign::ALIGN_XMID_YMAX);
        EXPECT_EQ(SvgAttributesParser::ParseSvgAlign("xMaxYMin"), SvgAlign::ALIGN_XMAX_YMIN);
        EXPECT_EQ(SvgAttributesParser::ParseSvgAlign("xMaxYMid"), SvgAlign::ALIGN_XMAX_YMID);
        EXPECT_EQ(SvgAttributesParser::ParseSvgAlign("xMaxYMax"), SvgAlign::ALIGN_XMAX_YMAX);
        EXPECT_EQ(SvgAttributesParser::ParseSvgAlign("none"), SvgAlign::ALIGN_NONE);
    }

    {
        EXPECT_EQ(SvgAttributesParser::ParseSvgAlign("unknown"), SvgAlign::ALIGN_XMID_YMID);
    }

    {
        EXPECT_EQ(SvgAttributesParser::ParseSvgMeetOrSlice("meet"), SvgMeetOrSlice::MEET);
        EXPECT_EQ(SvgAttributesParser::ParseSvgMeetOrSlice("slice"), SvgMeetOrSlice::SLICE);
    }

    {
        EXPECT_EQ(SvgAttributesParser::ParseSvgMeetOrSlice("unknown"), SvgMeetOrSlice::MEET);
    }
}

/**
 * @tc.name: SvgAttrParserColorFromHex001
 * @tc.desc: Test GetColorFromHexString and GetColorFrom4HexString
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserColorFromHex001, TestSize.Level1)
{
    {
        auto color = SvgAttributesParser::GetColorFromHexString("FF800080");
        EXPECT_EQ(color.GetValue(), Color(0x80FF8000).GetValue());
    }

    {
        auto color = SvgAttributesParser::GetColorFrom4HexString("f008");
        EXPECT_EQ(color.GetValue(), Color(0x88FF0000).GetValue());
}
}

/**
 * @tc.name: SvgAttrParserGetColor001
 * @tc.desc: Test GetColor and GetSpecialColor
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserGetColor001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetSpecialColor("red");
        EXPECT_TRUE(result.has_value());
        if (result.has_value()) {
            EXPECT_EQ(result.value().GetValue(), Color(0xffff0000).GetValue());
        }
    }

    {
        auto result = SvgAttributesParser::GetSpecialColor("notacolor");
        EXPECT_FALSE(result.has_value());
    }

    {
        auto color = SvgAttributesParser::GetColor("blue");
        EXPECT_EQ(color.GetValue(), Color(0xff0000ff).GetValue());
    }

    {
        auto color = SvgAttributesParser::GetColor("#FF0000");
        EXPECT_EQ(color.GetValue(), Color(0xFFFF0000).GetValue());
    }
}

/**
 * @tc.name: SvgAttrParserParseDimension001
 * @tc.desc: Test ParseDimension with featureEnable flag
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserParseDimension001, TestSize.Level1)
{
    {
        Dimension dim;
        SvgAttributesParser::ParseDimension("50px", dim, false);
        EXPECT_NEAR(dim.Value(), 50.0, 0.01);
    }

    {
        Dimension dim;
        SvgAttributesParser::ParseDimension("50px", dim, true);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PX);
        EXPECT_NEAR(dim.Value(), 50.0, 0.01);
    }

    {
        Dimension dim;
        SvgAttributesParser::ParseDimension("50%", dim, true);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PERCENT);
        EXPECT_NEAR(dim.Value(), 0.5, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserParseDouble001
 * @tc.desc: Test ParseDouble
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserParseDouble001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::ParseDouble("3.14");
        EXPECT_NEAR(result, 3.14, 0.01);
    }

    {
        auto result = SvgAttributesParser::ParseDouble("0");
        EXPECT_NEAR(result, 0.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::ParseDouble("-1.5");
        EXPECT_NEAR(result, -1.5, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserLineCapJoinStyle001
 * @tc.desc: Test GetLineCapStyle and GetLineJoinStyle
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg9, SvgAttrParserLineCapJoinStyle001, TestSize.Level1)
{
    {
        EXPECT_EQ(SvgAttributesParser::GetLineCapStyle("round"), LineCapStyle::ROUND);
        EXPECT_EQ(SvgAttributesParser::GetLineCapStyle("square"), LineCapStyle::SQUARE);
        EXPECT_EQ(SvgAttributesParser::GetLineCapStyle("butt"), LineCapStyle::BUTT);
        EXPECT_EQ(SvgAttributesParser::GetLineCapStyle("unknown"), LineCapStyle::BUTT);
    }

    {
        EXPECT_EQ(SvgAttributesParser::GetLineJoinStyle("bevel"), LineJoinStyle::BEVEL);
        EXPECT_EQ(SvgAttributesParser::GetLineJoinStyle("round"), LineJoinStyle::ROUND);
        EXPECT_EQ(SvgAttributesParser::GetLineJoinStyle("miter"), LineJoinStyle::MITER);
        EXPECT_EQ(SvgAttributesParser::GetLineJoinStyle("unknown"), LineJoinStyle::MITER);
    }
}

} // namespace OHOS::Ace::NG
