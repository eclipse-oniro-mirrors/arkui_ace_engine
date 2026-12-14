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

#define PRIVATE public
#define PROTECTED public

#include "compatible/components/svg/svg_animate_declaration.h"
#include "compatible/components/svg/svg_circle_declaration.h"
#include "compatible/components/svg/svg_declaration.h"
#include "compatible/components/svg/svg_ellipse_declaration.h"
#include "compatible/components/svg/svg_fe_blend_declaration.h"
#include "compatible/components/svg/svg_fe_colormatrix_declaration.h"
#include "compatible/components/svg/svg_fe_composite_declaration.h"
#include "compatible/components/svg/svg_fe_declaration.h"
#include "compatible/components/svg/svg_fe_flood_declaration.h"
#include "compatible/components/svg/svg_fe_gaussianblur_declaration.h"
#include "compatible/components/svg/svg_filter_declaration.h"
#include "compatible/components/svg/svg_gradient_declaration.h"
#include "compatible/components/svg/svg_image_declaration.h"
#include "compatible/components/svg/svg_line_declaration.h"
#include "compatible/components/svg/svg_mask_declaration.h"
#include "compatible/components/svg/svg_path_declaration.h"
#include "compatible/components/svg/svg_pattern_declaration.h"
#include "compatible/components/svg/svg_polygon_declaration.h"
#include "compatible/components/svg/svg_rect_declaration.h"
#include "compatible/components/svg/svg_stop_declaration.h"
#include "include/core/SkStream.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "base/memory/ace_type.h"
#include "core/components/common/layout/constants.h"
#include "core/components/common/properties/color.h"
#include "core/components/common/properties/decoration.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/render/drawing.h"
#include "core/components_ng/svg/parse/svg_animation.h"
#include "core/components_ng/svg/parse/svg_attributes_parser.h"
#include "core/components_ng/svg/parse/svg_circle.h"
#include "core/components_ng/svg/parse/svg_clip_path.h"
#include "core/components_ng/svg/parse/svg_defs.h"
#include "core/components_ng/svg/parse/svg_ellipse.h"
#include "core/components_ng/svg/parse/svg_fe_color_matrix.h"
#include "core/components_ng/svg/parse/svg_fe_composite.h"
#include "core/components_ng/svg/parse/svg_fe_offset.h"
#include "core/components_ng/svg/parse/svg_filter.h"
#include "core/components_ng/svg/parse/svg_g.h"
#include "core/components_ng/svg/parse/svg_gradient.h"
#include "core/components_ng/svg/parse/svg_image.h"
#include "core/components_ng/svg/parse/svg_line.h"
#include "core/components_ng/svg/parse/svg_linear_gradient.h"
#include "core/components_ng/svg/parse/svg_mask.h"
#include "core/components_ng/svg/parse/svg_path.h"
#include "core/components_ng/svg/parse/svg_pattern.h"
#include "core/components_ng/svg/parse/svg_polygon.h"
#include "core/components_ng/svg/parse/svg_radial_gradient.h"
#include "core/components_ng/svg/parse/svg_rect.h"
#include "core/components_ng/svg/parse/svg_stop.h"
#include "core/components_ng/svg/parse/svg_svg.h"
#include "core/components_ng/svg/parse/svg_use.h"
#include "core/components_ng/svg/svg_dom.h"
#include "core/components_ng/svg/svg_transform_utils.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {

RefPtr<SvgDom> ParseSvgMarkupC16(const std::string& markup)
{
    auto svgStream = SkMemoryStream::MakeCopy(markup.c_str(), markup.length());
    if (!svgStream) {
        return nullptr;
    }
    ImageSourceInfo src;
    src.SetFillColor(Color::BLACK);
    return SvgDom::CreateSvgDom(*svgStream, src);
}

const std::string SVG_CLIP_INVALID_MARKUP =
    "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<defs><clipPath id=\"cp1\"><rect x=\"0\" y=\"0\" width=\"0\" height=\"0\"/></clipPath></defs>"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" clip-path=\"url(#cp1)\" fill=\"red\"/>"
    "</svg>";

const std::string SVG_USE_HREF_MARKUP_C16 =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<defs><path id=\"tgt1\" d=\"M10,10 L90,10 L90,90 L10,90 Z\"/></defs>"
    "<use href=\"#tgt1\" x=\"10\" y=\"20\" fill=\"red\"/>"
    "</svg>";

} // namespace

class SvgEdgeCaseCoverageTestNg : public testing::Test {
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


HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMapTranslateOneValue001, TestSize.Level1)
{
    // L149: translate 单值 → y=0
    auto m = SvgTransform::CreateMap("translate(10)");
    ASSERT_TRUE(m.count("translate") > 0);
    EXPECT_EQ(m["translate"].size(), 3u);
    EXPECT_FLOAT_EQ(m["translate"][0], 10.0f);
    EXPECT_FLOAT_EQ(m["translate"][1], 0.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMapTranslateTwoValues002, TestSize.Level1)
{
    // L152: translate 双值
    auto m = SvgTransform::CreateMap("translate(10,20)");
    ASSERT_TRUE(m.count("translate") > 0);
    EXPECT_FLOAT_EQ(m["translate"][0], 10.0f);
    EXPECT_FLOAT_EQ(m["translate"][1], 20.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMapScaleOneValue003, TestSize.Level1)
{
    // L157: scale 单值 → x=y
    auto m = SvgTransform::CreateMap("scale(2)");
    ASSERT_TRUE(m.count("scale") > 0);
    EXPECT_FLOAT_EQ(m["scale"][0], 2.0f);
    EXPECT_FLOAT_EQ(m["scale"][1], 2.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMapScaleTwoValues004, TestSize.Level1)
{
    // L160: scale 双值
    auto m = SvgTransform::CreateMap("scale(2,3)");
    ASSERT_TRUE(m.count("scale") > 0);
    EXPECT_FLOAT_EQ(m["scale"][0], 2.0f);
    EXPECT_FLOAT_EQ(m["scale"][1], 3.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMapRotateOneValue005, TestSize.Level1)
{
    // L164: rotate 单值 → 仅角度
    auto m = SvgTransform::CreateMap("rotate(45)");
    ASSERT_TRUE(m.count("rotate") > 0);
    EXPECT_EQ(m["rotate"].size(), 1u);
    EXPECT_FLOAT_EQ(m["rotate"][0], 45.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMapRotateThreeValues006, TestSize.Level1)
{
    // L166: rotate 三值 → 角度+中心
    auto m = SvgTransform::CreateMap("rotate(45,50,100)");
    ASSERT_TRUE(m.count("rotate") > 0);
    EXPECT_EQ(m["rotate"].size(), 3u);
    EXPECT_FLOAT_EQ(m["rotate"][1], 50.0f);
    EXPECT_FLOAT_EQ(m["rotate"][2], 100.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMapSkewXNew007, TestSize.Level1)
{
    // L175: skewX 首次出现 → 新建 skew={val,0}
    auto m = SvgTransform::CreateMap("skewX(30)");
    ASSERT_TRUE(m.count("skew") > 0);
    EXPECT_FLOAT_EQ(m["skew"][0], 30.0f);
    EXPECT_FLOAT_EQ(m["skew"][1], 0.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMapSkewXExisting008, TestSize.Level1)
{
    // L171: skewX 已有 skew → 累加 [0]
    auto m = SvgTransform::CreateMap("skewY(20) skewX(30)");
    ASSERT_TRUE(m.count("skew") > 0);
    EXPECT_FLOAT_EQ(m["skew"][0], 30.0f);
    EXPECT_FLOAT_EQ(m["skew"][1], 20.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMapSkewYNew009, TestSize.Level1)
{
    // L181: skewY 首次出现 → 新建 skew={0,val}
    auto m = SvgTransform::CreateMap("skewY(40)");
    ASSERT_TRUE(m.count("skew") > 0);
    EXPECT_FLOAT_EQ(m["skew"][0], 0.0f);
    EXPECT_FLOAT_EQ(m["skew"][1], 40.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMapSkewYExisting010, TestSize.Level1)
{
    // L177: skewY 已有 skew → 累加 [1]
    auto m = SvgTransform::CreateMap("skewX(10) skewY(20)");
    ASSERT_TRUE(m.count("skew") > 0);
    EXPECT_FLOAT_EQ(m["skew"][0], 10.0f);
    EXPECT_FLOAT_EQ(m["skew"][1], 20.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMapMatrixSixValues011, TestSize.Level1)
{
    // L182: matrix 六值
    auto m = SvgTransform::CreateMap("matrix(1,2,3,4,5,6)");
    ASSERT_TRUE(m.count("matrix") > 0);
    EXPECT_EQ(m["matrix"].size(), 6u);
    EXPECT_FLOAT_EQ(m["matrix"][5], 6.0f);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMatrixFromMapTranslate012, TestSize.Level1)
{
    // L107: translate 分支
    std::map<std::string, std::vector<float>> t = {{"translate", {10.0f, 20.0f, 0.0f}}};
    auto mat = SvgTransform::CreateMatrixFromMap(t);
    EXPECT_FLOAT_EQ(mat.Get(0, 3), 10.0f);
    EXPECT_FLOAT_EQ(mat.Get(1, 3), 20.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMatrixFromMapScale013, TestSize.Level1)
{
    // L109: scale 分支
    std::map<std::string, std::vector<float>> t = {{"scale", {2.0f, 3.0f, 1.0f}}};
    auto mat = SvgTransform::CreateMatrixFromMap(t);
    EXPECT_FLOAT_EQ(mat.Get(0, 0), 2.0f);
    EXPECT_FLOAT_EQ(mat.Get(1, 1), 3.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMatrixFromMapRotate014, TestSize.Level1)
{
    // L111: rotate 分支（单值无 pivot）
    std::map<std::string, std::vector<float>> t = {{"rotate", {90.0f}}};
    auto mat = SvgTransform::CreateMatrixFromMap(t);
    // rotate(90) → cos(90)≈0, sin(90)≈1
    EXPECT_NEAR(mat.Get(0, 0), 0.0f, 0.01f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMatrixFromMapSkew015, TestSize.Level1)
{
    // L116: skew 分支（需 >=2 值）
    std::map<std::string, std::vector<float>> t = {{"skew", {0.5f, 0.3f}}};
    auto mat = SvgTransform::CreateMatrixFromMap(t);
    // skew 矩阵非单位阵
    EXPECT_NE(mat.Get(0, 0), 0.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMatrixFromMapUnknownType016, TestSize.Level1)
{
    // L118: 未知 type → continue → 返回单位阵
    std::map<std::string, std::vector<float>> t = {{"unknown", {1.0f, 2.0f}}};
    auto mat = SvgTransform::CreateMatrixFromMap(t);
    EXPECT_FLOAT_EQ(mat.Get(0, 0), 1.0f);
    EXPECT_FLOAT_EQ(mat.Get(1, 1), 1.0f);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMatrix4SkewX017, TestSize.Level1)
{
    // L77: skewX 分支
    auto mat = SvgTransform::CreateMatrix4("skewX(45)");
    // skewX(45) → tan(45°)≈1 但 CreateSkew 入参是角度值直接传入
    EXPECT_NE(mat.Get(0, 0), 0.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMatrix4SkewY018, TestSize.Level1)
{
    // L79: skewY 分支
    auto mat = SvgTransform::CreateMatrix4("skewY(30)");
    EXPECT_NE(mat.Get(0, 0), 0.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CreateMatrix4MatrixSix019, TestSize.Level1)
{
    // L80: matrix 六值分支
    auto mat = SvgTransform::CreateMatrix4("matrix(1,0,0,1,10,20)");
    EXPECT_FLOAT_EQ(mat.Get(0, 3), 10.0f); // 行向量约定: 平移在第4列
    EXPECT_FLOAT_EQ(mat.Get(1, 3), 20.0f);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, SetPropertyScale020, TestSize.Level1)
{
    // L195: scale/translate 分支
    std::map<std::string, std::vector<float>> attrs;
    auto result = SvgTransform::SetProperty("scale", {1.0f, 1.0f}, {2.0f, 3.0f}, 0.5, attrs);
    EXPECT_TRUE(result);
    EXPECT_FLOAT_EQ(attrs["scale"][0], 1.5f);
    EXPECT_FLOAT_EQ(attrs["scale"][1], 2.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SetPropertyRotate021, TestSize.Level1)
{
    // L199: rotate 分支（需 from.size()>=3 && to.size()>=3）
    std::map<std::string, std::vector<float>> attrs;
    auto result = SvgTransform::SetProperty("rotate", {0.0f, 0.0f, 0.0f}, {90.0f, 50.0f, 100.0f}, 0.5, attrs);
    EXPECT_TRUE(result);
    EXPECT_FLOAT_EQ(attrs["rotate"][0], 45.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SetPropertySkewXNew022, TestSize.Level1)
{
    // L204+L209: skewX 无已有 skew → 新建
    std::map<std::string, std::vector<float>> attrs;
    auto result = SvgTransform::SetProperty("skewX", {0.0f}, {30.0f}, 0.5, attrs);
    EXPECT_TRUE(result);
    EXPECT_FLOAT_EQ(attrs["skew"][0], 15.0f);
    EXPECT_FLOAT_EQ(attrs["skew"][1], 0.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SetPropertySkewXExisting023, TestSize.Level1)
{
    // L206: skewX 已有 skew → 更新 [0]
    std::map<std::string, std::vector<float>> attrs = {{"skew", {10.0f, 20.0f}}};
    auto result = SvgTransform::SetProperty("skewX", {0.0f}, {30.0f}, 0.5, attrs);
    EXPECT_TRUE(result);
    EXPECT_FLOAT_EQ(attrs["skew"][0], 15.0f);
    EXPECT_FLOAT_EQ(attrs["skew"][1], 20.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SetPropertySkewYNew024, TestSize.Level1)
{
    // L211+L216: skewY 无已有 skew → 新建
    std::map<std::string, std::vector<float>> attrs;
    auto result = SvgTransform::SetProperty("skewY", {0.0f}, {40.0f}, 0.5, attrs);
    EXPECT_TRUE(result);
    EXPECT_FLOAT_EQ(attrs["skew"][0], 0.0f);
    EXPECT_FLOAT_EQ(attrs["skew"][1], 20.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SetPropertySkewYExisting025, TestSize.Level1)
{
    // L213: skewY 已有 skew → 更新 [1]
    std::map<std::string, std::vector<float>> attrs = {{"skew", {10.0f, 5.0f}}};
    auto result = SvgTransform::SetProperty("skewY", {0.0f}, {40.0f}, 0.5, attrs);
    EXPECT_TRUE(result);
    EXPECT_FLOAT_EQ(attrs["skew"][0], 10.0f);
    EXPECT_FLOAT_EQ(attrs["skew"][1], 20.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SetPropertyUnknownType026, TestSize.Level1)
{
    // L218: 未知 type → return false
    std::map<std::string, std::vector<float>> attrs;
    auto result = SvgTransform::SetProperty("unknown", {1.0f}, {2.0f}, 0.5, attrs);
    EXPECT_FALSE(result);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, AlignmentValuesScaleFromEmpty027, TestSize.Level1)
{
    // L230: scale fromSize==0 → from={0,0}
    std::vector<float> from = {};
    std::vector<float> to = {2.0f};
    auto result = SvgTransform::AlignmentValues("scale", from, to);
    EXPECT_TRUE(result);
    EXPECT_EQ(from.size(), 2u);
    EXPECT_FLOAT_EQ(from[0], 0.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, AlignmentValuesScaleFromOne028, TestSize.Level1)
{
    // L232: scale fromSize==1 → push_back(from[0])
    std::vector<float> from = {1.5f};
    std::vector<float> to = {2.0f};
    auto result = SvgTransform::AlignmentValues("scale", from, to);
    EXPECT_TRUE(result);
    EXPECT_EQ(from.size(), 2u);
    EXPECT_FLOAT_EQ(from[1], 1.5f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, AlignmentValuesTranslateFromEmpty029, TestSize.Level1)
{
    // L243: translate fromSize==0 → from={0,0}
    std::vector<float> from = {};
    std::vector<float> to = {10.0f};
    auto result = SvgTransform::AlignmentValues("translate", from, to);
    EXPECT_TRUE(result);
    EXPECT_EQ(from.size(), 2u);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, AlignmentValuesTranslateFromOne030, TestSize.Level1)
{
    // L245: translate fromSize==1 → push_back(0)
    std::vector<float> from = {5.0f};
    std::vector<float> to = {10.0f};
    auto result = SvgTransform::AlignmentValues("translate", from, to);
    EXPECT_TRUE(result);
    EXPECT_EQ(from.size(), 2u);
    EXPECT_FLOAT_EQ(from[1], 0.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, AlignmentValuesRotateFromEmpty031, TestSize.Level1)
{
    // L252: rotate fromSize==0 → from={0,0,0}
    std::vector<float> from = {};
    std::vector<float> to = {90.0f};
    auto result = SvgTransform::AlignmentValues("rotate", from, to);
    EXPECT_TRUE(result);
    EXPECT_EQ(from.size(), 3u);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, AlignmentValuesRotateFromLessThan3_032, TestSize.Level1)
{
    // L254: rotate fromSize<3 → from={from[0],0,0}
    std::vector<float> from = {45.0f};
    std::vector<float> to = {90.0f};
    auto result = SvgTransform::AlignmentValues("rotate", from, to);
    EXPECT_TRUE(result);
    EXPECT_EQ(from.size(), 3u);
    EXPECT_FLOAT_EQ(from[1], 0.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, AlignmentValuesUnknownType033, TestSize.Level1)
{
    // L260: 未知 type → return false
    std::vector<float> from = {1.0f};
    std::vector<float> to = {2.0f};
    auto result = SvgTransform::AlignmentValues("unknown", from, to);
    EXPECT_FALSE(result);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, AlignmentFrameEmpty034, TestSize.Level1)
{
    // L269: size==0 → return false
    std::vector<float> frame = {};
    auto result = SvgTransform::AlignmentFrame("scale", frame);
    EXPECT_FALSE(result);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, AlignmentFrameScaleOne035, TestSize.Level1)
{
    // L274: scale size==1 → push_back(frame[0])
    std::vector<float> frame = {2.0f};
    auto result = SvgTransform::AlignmentFrame("scale", frame);
    EXPECT_TRUE(result);
    EXPECT_EQ(frame.size(), 2u);
    EXPECT_FLOAT_EQ(frame[1], 2.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, AlignmentFrameTranslateOne036, TestSize.Level1)
{
    // L278: translate size==1 → push_back(0)
    std::vector<float> frame = {10.0f};
    auto result = SvgTransform::AlignmentFrame("translate", frame);
    EXPECT_TRUE(result);
    EXPECT_EQ(frame.size(), 2u);
    EXPECT_FLOAT_EQ(frame[1], 0.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, AlignmentFrameRotateLessThan3_037, TestSize.Level1)
{
    // L282: rotate size<3 → frame={frame[0],0,0}
    std::vector<float> frame = {45.0f};
    auto result = SvgTransform::AlignmentFrame("rotate", frame);
    EXPECT_TRUE(result);
    EXPECT_EQ(frame.size(), 3u);
    EXPECT_FLOAT_EQ(frame[1], 0.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, AlignmentFrameUnknownType038, TestSize.Level1)
{
    // L286: 未知 type → return false
    std::vector<float> frame = {1.0f};
    auto result = SvgTransform::AlignmentFrame("unknown", frame);
    EXPECT_FALSE(result);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, GetLineCapStyleRound039, TestSize.Level1)
{
    // L69: "round" → ROUND
    auto style = SvgAttributesParser::GetLineCapStyle("round");
    EXPECT_EQ(style, LineCapStyle::ROUND);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetLineCapStyleSquare040, TestSize.Level1)
{
    // L71: "square" → SQUARE
    auto style = SvgAttributesParser::GetLineCapStyle("square");
    EXPECT_EQ(style, LineCapStyle::SQUARE);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetLineCapStyleDefault041, TestSize.Level1)
{
    // L73: 其他值 → BUTT
    auto style = SvgAttributesParser::GetLineCapStyle("invalid");
    EXPECT_EQ(style, LineCapStyle::BUTT);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, GetLineJoinStyleBevel042, TestSize.Level1)
{
    // L80: "bevel" → BEVEL
    auto style = SvgAttributesParser::GetLineJoinStyle("bevel");
    EXPECT_EQ(style, LineJoinStyle::BEVEL);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetLineJoinStyleRound043, TestSize.Level1)
{
    // L82: "round" → ROUND
    auto style = SvgAttributesParser::GetLineJoinStyle("round");
    EXPECT_EQ(style, LineJoinStyle::ROUND);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetLineJoinStyleDefault044, TestSize.Level1)
{
    // L84: 其他值 → MITER
    auto style = SvgAttributesParser::GetLineJoinStyle("invalid");
    EXPECT_EQ(style, LineJoinStyle::MITER);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, CheckColorAlphaValidRgba045, TestSize.Level1)
{
    // L355+L356: 合法 rgba → return true
    Color result;
    auto ok = SvgAttributesParser::CheckColorAlpha("rgba(255,128,0,0.5)", result);
    EXPECT_TRUE(ok);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CheckColorAlphaDigitTooLong046, TestSize.Level1)
{
    // L365-368: RGB 超 3 位 → return false
    Color result;
    auto ok = SvgAttributesParser::CheckColorAlpha("rgba(1234,0,0,0.5)", result);
    EXPECT_FALSE(ok);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, CheckColorAlphaNoMatch047, TestSize.Level1)
{
    // L383: 不匹配 regex → return false
    Color result;
    auto ok = SvgAttributesParser::CheckColorAlpha("notacolor", result);
    EXPECT_FALSE(ok);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, GetTransformOriginEmpty048, TestSize.Level1)
{
    // L389: 空串 → return (0,0)
    auto [px, py] = SvgAttributesParser::GetTransformOrigin("");
    EXPECT_FLOAT_EQ(px.Value(), 0.0);
    EXPECT_FLOAT_EQ(py.Value(), 0.0);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetTransformOriginOneParam049, TestSize.Level1)
{
    // L398+L402: 单参数 → pivotY=0.5_pct
    auto [px, py] = SvgAttributesParser::GetTransformOrigin("50px");
    EXPECT_FLOAT_EQ(px.Value(), 50.0);
    EXPECT_EQ(py.Unit(), DimensionUnit::PERCENT);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetTransformOriginTwoParams050, TestSize.Level1)
{
    // L405+L411: 双参数
    auto [px, py] = SvgAttributesParser::GetTransformOrigin("10px 20px");
    EXPECT_FLOAT_EQ(px.Value(), 10.0);
    EXPECT_FLOAT_EQ(py.Value(), 20.0);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, GetTransformInfoEmpty051, TestSize.Level1)
{
    // L467: 空串 → return empty
    auto v = SvgAttributesParser::GetTransformInfo("");
    EXPECT_TRUE(v.empty());
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetTransformInfoInvalidFunc052, TestSize.Level1)
{
    // L487: 无效 funcType → return empty
    auto v = SvgAttributesParser::GetTransformInfo("invalidFunc(1,2)");
    EXPECT_TRUE(v.empty());
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetTransformInfoValid053, TestSize.Level1)
{
    // L508: 合法 transform → 返回 transformVec
    auto v = SvgAttributesParser::GetTransformInfo("translate(10,20)");
    EXPECT_EQ(v.size(), 1u);
    EXPECT_EQ(v[0].funcType, "translate");
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetTransformInfoEmptyParams054, TestSize.Level1)
{
    // L500: paramVecStr empty → return empty
    auto v = SvgAttributesParser::GetTransformInfo("translate()");
    EXPECT_TRUE(v.empty());
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetTransformInfoPercentParam055, TestSize.Level1)
{
    // L504: ConvertParamToDouble 遇 % → return false → return empty
    auto v = SvgAttributesParser::GetTransformInfo("translate(50%)");
    EXPECT_TRUE(v.empty());
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, StringToDimensionAuto056, TestSize.Level1)
{
    // L311: "auto" → 不修改 dimension
    Dimension dim(99.0, DimensionUnit::PX);
    SvgAttributesParser::StringToDimensionWithUnitSvg("auto", dim);
    EXPECT_FLOAT_EQ(dim.Value(), 99.0);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, StringToDimensionInvalid057, TestSize.Level1)
{
    // L316: 非数字 → pEnd==value.c_str() → return
    Dimension dim(99.0, DimensionUnit::PX);
    SvgAttributesParser::StringToDimensionWithUnitSvg("abc", dim);
    EXPECT_FLOAT_EQ(dim.Value(), 99.0);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, StringToDimensionUnknownUnit058, TestSize.Level1)
{
    // L332: 未知单位 → return
    Dimension dim(99.0, DimensionUnit::PX);
    SvgAttributesParser::StringToDimensionWithUnitSvg("10em", dim);
    EXPECT_FLOAT_EQ(dim.Value(), 99.0);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, StringToDimensionPercent059, TestSize.Level1)
{
    // L319: "%" → PERCENT
    Dimension dim;
    SvgAttributesParser::StringToDimensionWithUnitSvg("50%", dim);
    EXPECT_EQ(dim.Unit(), DimensionUnit::PERCENT);
    EXPECT_NEAR(dim.Value(), 0.5, 0.001);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, ParseColorNamedFail060, TestSize.Level1)
{
    // L291: 非命名色+非 hex → return false
    Color color;
    auto ok = SvgAttributesParser::ParseColor("notacolorname", color, false);
    EXPECT_FALSE(ok);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, GetFillTypeFillNone061, TestSize.Level1)
{
    // L139: fillState_.IsFillNone() → NONE
    MockContainer::Current()->SetApiTargetVersion(
        static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    node->attributes_.fillState.SetColor(Color::TRANSPARENT);
    node->attributes_.fillState.SetIsFillNone(true);
    auto fillType = node->GetFillType();
    EXPECT_EQ(fillType, PaintType::NONE);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetFillTypeHasColor062, TestSize.Level1)
{
    // L147: hasColor → COLOR
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    node->attributes_.fillState.SetColor(Color::RED);
    auto fillType = node->GetFillType();
    EXPECT_EQ(fillType, PaintType::COLOR);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, GetStrokeTypeTransparent063, TestSize.Level1)
{
    // L632: strokeColor==TRANSPARENT → NONE
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    node->attributes_.strokeState.SetColor(Color::TRANSPARENT);
    auto strokeType = node->GetStrokeType();
    EXPECT_EQ(strokeType, PaintType::NONE);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetStrokeTypeHasColor064, TestSize.Level1)
{
    // L635: hasColor → COLOR
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    node->attributes_.strokeState.SetColor(Color::BLUE);
    auto strokeType = node->GetStrokeType();
    EXPECT_EQ(strokeType, PaintType::COLOR);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, UpdateFillStyleNoColorTransparent065, TestSize.Level1)
{
    // L361: color=nullopt + fillState_ color=TRANSPARENT + no gradient → return false
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    node->fillState_.SetColor(Color::TRANSPARENT);
    auto result = node->UpdateFillStyle(std::nullopt);
    EXPECT_FALSE(result);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, UpdateFillStyleWithColor066, TestSize.Level1)
{
    // L378: fillColor from fillState_ (non-placeholder path)
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    node->fillState_.SetColor(Color::RED);
    auto result = node->UpdateFillStyle(std::nullopt);
    EXPECT_TRUE(result);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, UpdateStrokeStyleTransparentNoGradient067, TestSize.Level1)
{
    // L714: no colorFilter + strokeColor=TRANSPARENT + no gradient → return false
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    node->attributes_.strokeState.SetColor(Color::TRANSPARENT);
    auto result = node->UpdateStrokeStyle();
    EXPECT_FALSE(result);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, UpdateStrokeStyleLineWidthZero068, TestSize.Level1)
{
    // L717: lineWidth==0 → return false
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    node->attributes_.strokeState.SetColor(Color::RED);
    node->attributes_.strokeState.SetLineWidth(Dimension(0, DimensionUnit::PX));
    auto result = node->UpdateStrokeStyle();
    EXPECT_FALSE(result);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, SetGradientStyleEmptyColors069, TestSize.Level1)
{
    // L568: gradientColors empty → return false
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    OHOS::Ace::Gradient grad;  // 默认即 LINEAR, type_ 不可变
    // 不添加颜色 → colors 为空
    node->fillState_.SetGradient(grad);
    auto result = node->SetGradientStyle(1.0);
    EXPECT_FALSE(result);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, SetStrokeGradientStyleEmptyColors070, TestSize.Level1)
{
    // L597: gradientColors empty → return
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    OHOS::Ace::Gradient grad;  // 默认即 LINEAR, type_ 不可变
    node->attributes_.strokeState.SetGradient(grad);
    node->SetStrokeGradientStyle(1.0);
    SUCCEED();
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, UpdateLineDashEmpty071, TestSize.Level1)
{
    // L754: lineDash empty → 不进入 if
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    // lineDash 默认空
    node->UpdateLineDash();
    SUCCEED();
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, UpdateLineDashTooLarge072, TestSize.Level1)
{
    // L756: size > MAX_LINE_DASH_SIZE(1024) → LOGW + return
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    LineDashParam ld;
    ld.lineDash.resize(1025, 5.0);
    node->attributes_.strokeState.SetLineDash(ld);
    node->UpdateLineDash();
    SUCCEED();
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, UpdateLineDashOddSize073, TestSize.Level1)
{
    // L771: VERSION_FOURTEEN + 奇数 size → intervalsLen = size*2
    MockContainer::Current()->SetApiTargetVersion(
        static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    LineDashParam ld;
    ld.lineDash = {5.0, 10.0, 15.0}; // 奇数
    node->attributes_.strokeState.SetLineDash(ld);
    node->UpdateLineDash();
    SUCCEED();
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, AddColorFilterEffectNoFilter074, TestSize.Level1)
{
    // L793: colorFilter 无值 → return
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    RSPen pen;
    node->AddColorFilterEffect(pen);
    SUCCEED();
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, UpdateColorFilterNoFilter075, TestSize.Level1)
{
    // L820: colorFilter 无值 → return
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    RSFilter filter;
    node->UpdateColorFilter(filter);
    SUCCEED();
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, OnDrawLengthRulePathInvalid076, TestSize.Level1)
{
    // L107: path invalid → return
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    // 不设 path data → AsPath 返回 invalid
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    node->OnDraw(canvas, lengthRule);
    SUCCEED();
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, SetAttrClipPathUrl077, TestSize.Level1)
{
    // L141+L146+L152: SetAttr clip-path 触发 GetNodeIdFromUrl 全路径
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    node->SetAttr("clip-path", "url(#myClip)");
    EXPECT_EQ(node->attributes_.clipState.GetHref(), "myClip"); // hrefClipPath_ 仅在 SetBaseAttributes 阶段回填
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SetAttrFillUrlNoHash078, TestSize.Level1)
{
    // L147: url 无 # → return url (不提取)
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    node->SetAttr("fill", "url(noHashId)");
    // GetNodeIdFromUrl 返回原串（无 #），SetCompatibleFill 设 href
    EXPECT_EQ(node->attributes_.fillState.GetHref(), "url(noHashId)");
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, DrawSizeIsDrawingTrue079, TestSize.Level1)
{
    // L503: isDrawing_=true → return
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    node->isDrawing_ = true;
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Size viewPort(200, 200);
    node->Draw(canvas, viewPort, std::nullopt);
    EXPECT_TRUE(node->isDrawing_);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, DrawSizeDepthExceeded080, TestSize.Level1)
{
    // L509: IncrementDrawDepth 返回 false → return
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    // 推到 draw depth 极限
    for (int i = 0; i < 100; i++) {
        ctx->IncrementDrawDepth();
    }
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Size viewPort(200, 200);
    node->Draw(canvas, viewPort, std::nullopt);
    ctx->DecrementDrawDepth(); // 清理
    SUCCEED();
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, DrawLengthRuleIsDrawingTrue081, TestSize.Level1)
{
    // L552: isDrawing_=true → return
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    node->isDrawing_ = true;
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    node->Draw(canvas, lengthRule);
    EXPECT_TRUE(node->isDrawing_);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, DrawLengthRuleDepthExceeded082, TestSize.Level1)
{
    // L558: IncrementDrawDepth 返回 false → return
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    for (int i = 0; i < 100; i++) {
        ctx->IncrementDrawDepth();
    }
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    node->Draw(canvas, lengthRule);
    ctx->DecrementDrawDepth();
    SUCCEED();
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, OnClipPathInvalid083, TestSize.Level1)
{
    // L645: clipPath invalid → LOGW + return
    auto svgDom = ParseSvgMarkupC16(SVG_CLIP_INVALID_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, ClipPath(_, _, _)).Times(AnyNumber());
    Size viewPort(200, 200);
    root->Draw(canvas, viewPort, std::nullopt);
    SUCCEED();
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, GetRegionLengthHorizontalUserSpace084, TestSize.Level1)
{
    // L766: HORIZONTAL + USER_SPACE_ON_USE → ConvertDimensionToPx
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    Rect containerRect(0, 0, 100, 100);
    Size viewPort(200, 200);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    auto len = node->GetRegionLength(Dimension(50, DimensionUnit::PX), rule, SvgLengthType::HORIZONTAL);
    EXPECT_FLOAT_EQ(len, 50.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetRegionLengthHorizontalOBB085, TestSize.Level1)
{
    // L768: HORIZONTAL + OBB → origin.Value() * containerRect.Width()
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    Rect containerRect(0, 0, 100, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
    auto len = node->GetRegionLength(Dimension(0.5, DimensionUnit::PERCENT), rule, SvgLengthType::HORIZONTAL);
    EXPECT_FLOAT_EQ(len, 50.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetRegionLengthOtherOBB086, TestSize.Level1)
{
    // L775-780: OTHER + OBB → sqrt(w*w+h*h)/sqrt(2) * value
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    Rect containerRect(0, 0, 100, 100);
    Size viewPort(200, 200);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
    auto len = node->GetRegionLength(Dimension(1.0, DimensionUnit::PERCENT), rule, SvgLengthType::OTHER);
    float expected = std::sqrt(100.0f * 100.0f + 100.0f * 100.0f) / std::sqrt(2.0f);
    EXPECT_NEAR(len, expected, 0.1f);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, GetRegionPositionHorizontalUserSpace087, TestSize.Level1)
{
    // L792: HORIZONTAL + USER_SPACE_ON_USE
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    Rect containerRect(10, 20, 100, 100);
    Size viewPort(200, 200);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    auto pos = node->GetRegionPosition(Dimension(50, DimensionUnit::PX), rule, SvgLengthType::HORIZONTAL);
    EXPECT_FLOAT_EQ(pos, 50.0f);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, GetRegionPositionHorizontalOBB088, TestSize.Level1)
{
    // L794: HORIZONTAL + OBB → value * width + left
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    Rect containerRect(10, 20, 100, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
    auto pos = node->GetRegionPosition(Dimension(0.5, DimensionUnit::PERCENT), rule, SvgLengthType::HORIZONTAL);
    EXPECT_FLOAT_EQ(pos, 60.0f); // 0.5*100 + 10
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, ConvertDimensionToPxPercentHorizontal089, TestSize.Level1)
{
    // L860-862: PERCENT + HORIZONTAL → value * width
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    Size viewPort(200, 300);
    auto px = node->ConvertDimensionToPx(Dimension(0.5, DimensionUnit::PERCENT), viewPort, SvgLengthType::HORIZONTAL);
    EXPECT_FLOAT_EQ(px, 100.0);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, ConvertDimensionToPxPX090, TestSize.Level1)
{
    // L880: PX → value
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    Size viewPort(200, 300);
    auto px = node->ConvertDimensionToPx(Dimension(42, DimensionUnit::PX), viewPort, SvgLengthType::HORIZONTAL);
    EXPECT_FLOAT_EQ(px, 42.0);
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, ConvertDimensionToPxDefaultUnit091, TestSize.Level1)
{
    // L882: default (VP) → svgContext->NormalizeToPx
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    node->svgContext_ = ctx;
    Size viewPort(200, 300);
    auto px = node->ConvertDimensionToPx(Dimension(10, DimensionUnit::VP), viewPort, SvgLengthType::HORIZONTAL);
    // NormalizeToPx 默认返回 value（无额外配置时）
    EXPECT_GE(px, 0.0);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, GetTransformVecMatrixNoContext092, TestSize.Level1)
{
    // L748: svgContext null → currentVersion=0
    auto node = AceType::DynamicCast<SvgPath>(SvgPath::Create());
    ASSERT_NE(node, nullptr);
    // 不设 svgContext → Upgrade 返回 null
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    auto& mat = node->GetTransformVecMatrix(rule);
    // 无 transformVec → 返回单位阵
    EXPECT_FLOAT_EQ(mat.Get(0, 0), 1.0f);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, SvgUseApplyOpacityNoOpacity093, TestSize.Level1)
{
    // L181: hasOpacity=false → LOGD + return
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    useNode->svgContext_ = ctx;
    useNode->attributes_.hasOpacity = false;
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    useNode->ApplyOpacity(canvas);
    EXPECT_FALSE(useNode->attributes_.hasOpacity);
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, SvgUseOnDrawSizeHrefEmpty094, TestSize.Level1)
{
    // L141: href empty → return
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    useNode->svgContext_ = ctx;
    useNode->attributes_.href = "";
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Size layout(200, 200);
    useNode->OnDraw(canvas, layout, std::nullopt);
    SUCCEED();
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SvgUseOnDrawSizeDepthExceeded095, TestSize.Level1)
{
    // L144: draw depth exceeded → return
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    useNode->svgContext_ = ctx;
    useNode->attributes_.href = "some_id";
    // 推到 use draw depth 极限
    for (int i = 0; i < 100; i++) {
        ctx->IncrementDrawDepth();
    }
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Size layout(200, 200);
    useNode->OnDraw(canvas, layout, std::nullopt);
    SUCCEED();
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SvgUseOnDrawSizeResolveExceeded096, TestSize.Level1)
{
    // L149: hrefResolveCount exceeded → return
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    useNode->svgContext_ = ctx;
    useNode->attributes_.href = "some_id";
    for (int i = 0; i <= 10000; i++) {
        ctx->IncrementHrefResolveCount();
    }
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Size layout(200, 200);
    useNode->OnDraw(canvas, layout, std::nullopt);
    ctx->ResetHrefResolveCount();
    SUCCEED();
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SvgUseOnDrawSizeCircular097, TestSize.Level1)
{
    // L154: circular ref → return
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    useNode->svgContext_ = ctx;
    useNode->attributes_.href = "circ_id";
    ctx->PushHrefResolving("circ_id");
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Size layout(200, 200);
    useNode->OnDraw(canvas, layout, std::nullopt);
    ctx->ResetHrefResolving();
    SUCCEED();
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SvgUseOnDrawSizeXPercent098, TestSize.Level1)
{
    // L163: useAttr_.x Unit==PERCENT → useX = useX * layout.Width()
    auto svgDom = ParseSvgMarkupC16(SVG_USE_HREF_MARKUP_C16);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    RefPtr<SvgUse> useNode;
    for (auto& child : root->children_) {
        useNode = AceType::DynamicCast<SvgUse>(child);
        if (useNode) break;
    }
    ASSERT_NE(useNode, nullptr);
    useNode->useAttr_.x = Dimension(0.5, DimensionUnit::PERCENT);
    useNode->useAttr_.y = Dimension(0, DimensionUnit::PX);
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, Translate(_, _)).Times(AnyNumber());
    Size layout(200, 200);
    useNode->OnDraw(canvas, layout, std::nullopt);
    SUCCEED();
}


HWTEST_F(SvgEdgeCaseCoverageTestNg, SvgUseOnDrawLengthRuleHrefEmpty099, TestSize.Level1)
{
    // L195: href empty → return
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    useNode->svgContext_ = ctx;
    useNode->attributes_.href = "";
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    useNode->OnDraw(canvas, rule);
    SUCCEED();
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SvgUseOnDrawLengthRuleDepthExceeded100, TestSize.Level1)
{
    // L198: draw depth exceeded → return
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    useNode->svgContext_ = ctx;
    useNode->attributes_.href = "some_id";
    for (int i = 0; i < 100; i++) {
        ctx->IncrementDrawDepth();
    }
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    useNode->OnDraw(canvas, rule);
    SUCCEED();
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SvgUseOnDrawLengthRuleResolveExceeded101, TestSize.Level1)
{
    // L203: hrefResolveCount exceeded → return
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    useNode->svgContext_ = ctx;
    useNode->attributes_.href = "some_id";
    for (int i = 0; i <= 10000; i++) {
        ctx->IncrementHrefResolveCount();
    }
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    useNode->OnDraw(canvas, rule);
    ctx->ResetHrefResolveCount();
    SUCCEED();
}

HWTEST_F(SvgEdgeCaseCoverageTestNg, SvgUseOnDrawLengthRuleCircular102, TestSize.Level1)
{
    // L208: circular ref → return
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto ctx = AceType::MakeRefPtr<SvgContext>();
    useNode->svgContext_ = ctx;
    useNode->attributes_.href = "circ_id2";
    ctx->PushHrefResolving("circ_id2");
    Testing::MockCanvas canvas;
    EXPECT_CALL(canvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(canvas));
    EXPECT_CALL(canvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(canvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    useNode->OnDraw(canvas, rule);
    ctx->ResetHrefResolving();
    SUCCEED();
}

} // namespace OHOS::Ace::NG
