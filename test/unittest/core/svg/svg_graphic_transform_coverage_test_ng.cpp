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

// Coverage tests for svg module pattern/util classes.
//             UpdateStrokeGradient/UpdateFillStyle/SetGradientStyle/SetStrokeGradientStyle/
//             UpdateStrokeStyle/UpdateLineDash/AddColorFilterEffect/UpdateColorFilter
//             AlignmentValues/AlignmentFrame/SetProperty
//             CheckColorAlpha/GetTransformOrigin/GetTransformInfo/ParseSvgMeetOrSlice/
//             IsBalanced/ConvertParamToDouble

#include <string>
#include <map>
#include <vector>
#include <cmath>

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
#include "base/geometry/matrix4.h"
#include "base/geometry/dimension.h"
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

// 用于 OnDraw / gradient 测试的 SVG markup
const std::string SVG_LINEAR_GRADIENT_FILL =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<defs>"
    "<linearGradient id=\"lg1\" x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"0%\">"
    "<stop offset=\"0%\" style=\"stop-color:rgb(255,255,0);stop-opacity:1\"/>"
    "<stop offset=\"100%\" style=\"stop-color:rgb(255,0,0);stop-opacity:1\"/>"
    "</linearGradient>"
    "</defs>"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#lg1)\"/>"
    "</svg>";

const std::string SVG_LINEAR_STROKE =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<defs>"
    "<linearGradient id=\"lg2\" x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"0%\">"
    "<stop offset=\"0%\" style=\"stop-color:rgb(0,255,0);stop-opacity:1\"/>"
    "<stop offset=\"100%\" style=\"stop-color:rgb(0,0,255);stop-opacity:1\"/>"
    "</linearGradient>"
    "</defs>"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" stroke=\"url(#lg2)\" stroke-width=\"3\"/>"
    "</svg>";

RefPtr<SvgDom> ParseSvgMarkup(const std::string& markup)
{
    auto svgStream = SkMemoryStream::MakeCopy(markup.c_str(), markup.length());
    if (!svgStream) {
        return nullptr;
    }
    ImageSourceInfo src;
    src.SetFillColor(Color::BLACK);
    return SvgDom::CreateSvgDom(*svgStream, src);
}

RefPtr<SvgCircle> CreateCircleWithContext(RefPtr<SvgContext>& svgContext)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);
    return circle;
}

void SetupMockCanvas(Testing::MockCanvas& mockCanvas)
{
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
}

} // namespace

class SvgGraphicTransformCoverageTestNg : public testing::Test {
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

// ============================================================
// ============================================================

/**
 * @tc.name: OnDraw_Size_FillApiLt14_001
 * @tc.desc: API<14 + fill href 非空 → 走旧路径 refSvgNode->Draw
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, OnDraw_Size_FillApiLt14_001, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));

    auto svgDom = ParseSvgMarkup(SVG_LINEAR_GRADIENT_FILL);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    RefPtr<SvgGraphic> graphicNode;
    for (auto& child : root->children_) {
        graphicNode = AceType::DynamicCast<SvgGraphic>(child);
        if (graphicNode) {
            break;
        }
    }
    ASSERT_NE(graphicNode, nullptr);

    Testing::MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);
    Size viewPort(200, 200);
    graphicNode->OnDraw(mockCanvas, viewPort, std::nullopt);

    MockContainer::TearDown();
    SUCCEED();
}

/**
 * @tc.name: OnDraw_Size_FillApiGe14_002
 * @tc.desc: API>=14 + fill href 指向 SvgPattern → SetBoundingBoxRect + Draw
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, OnDraw_Size_FillApiGe14_002, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    auto patternNode = SvgPattern::Create();
    svgContext->Push("pat1", patternNode);
    circle->svgContext_ = svgContext;
    circle->fillState_.SetHref("pat1");
    circle->fillState_.SetColor(Color::RED);

    Testing::MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);
    Size viewPort(200, 200);
    circle->OnDraw(mockCanvas, viewPort, std::nullopt);

    MockContainer::TearDown();
    SUCCEED();
}

/**
 * @tc.name: OnDraw_LengthRule_InvalidPath_003
 * @tc.desc: AsPath 返回无效 path → !path.IsValid() → return
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, OnDraw_LengthRule_InvalidPath_003, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    Testing::MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);
    Rect containerRect(0, 0, 0, 0);
    Size viewPort(0, 0);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    circle->OnDraw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: OnDraw_LengthRule_FillAndStroke_004
 * @tc.desc: fillType != NONE + lineWidth > 0 + strokeType != NONE → fill + stroke
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, OnDraw_LengthRule_FillAndStroke_004, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_LINEAR_STROKE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    RefPtr<SvgGraphic> graphicNode;
    for (auto& child : root->children_) {
        graphicNode = AceType::DynamicCast<SvgGraphic>(child);
        if (graphicNode) {
            break;
        }
    }
    ASSERT_NE(graphicNode, nullptr);

    Testing::MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    graphicNode->OnDraw(mockCanvas, lengthRule);
    SUCCEED();
}

// ============================================================
// ============================================================

/**
 * @tc.name: GetHrefType_LinearGradient_005
 * @tc.desc: href 指向 SvgLinearGradient → 返回 LINEAR_GRADIENT
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, GetHrefType_LinearGradient_005, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_LINEAR_GRADIENT_FILL);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    RefPtr<SvgGraphic> graphicNode;
    for (auto& child : root->children_) {
        graphicNode = AceType::DynamicCast<SvgGraphic>(child);
        if (graphicNode) {
            break;
        }
    }
    ASSERT_NE(graphicNode, nullptr);

    // 自包含：新建空上下文并注册真 SvgLinearGradient 节点（parse 不自动注册 id）
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    auto lgNode = SvgLinearGradient::Create();
    svgContext->Push("lg1", lgNode);
    graphicNode->svgContext_ = svgContext;

    auto hrefType = graphicNode->GetHrefType("lg1");
    EXPECT_EQ(hrefType, PaintType::LINEAR_GRADIENT);
}

/**
 * @tc.name: GetHrefType_RadialGradientNode_006
 * @tc.desc: href 指向 SvgRadialGradient 节点 → 返回 RADIAL_GRADIENT
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, GetHrefType_RadialGradientNode_006, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    auto radialNode = SvgRadialGradient::Create();  // InstanceOf 需要真实派生类
    svgContext->Push("rg1", radialNode);
    circle->svgContext_ = svgContext;

    auto hrefType = circle->GetHrefType("rg1");
    EXPECT_EQ(hrefType, PaintType::RADIAL_GRADIENT);
}

// ============================================================
// ============================================================

/**
 * @tc.name: SetLinearGradient_ApiGe14_NearEqual_007
 * @tc.desc: API>=14 + x1≈y1 + x2≈y2 → RectifyTargetSize
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, SetLinearGradient_ApiGe14_NearEqual_007, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    circle->attributes_.fillState.SetColor(Color::RED);

    OHOS::Ace::Gradient gradient;
    auto& lg = gradient.GetLinearGradient();
    lg.x1 = Dimension(0.5, DimensionUnit::PERCENT);
    lg.y1 = Dimension(0.5, DimensionUnit::PERCENT);
    lg.x2 = Dimension(50.0, DimensionUnit::PERCENT);
    lg.y2 = Dimension(50.0, DimensionUnit::PERCENT);

    Size viewPort(200, 200);
    circle->SetLinearGradient(viewPort, gradient);

    MockContainer::TearDown();
    SUCCEED();
}

// ============================================================
// ============================================================

/**
 * @tc.name: UpdateFillGradient_LinearType_008
 * @tc.desc: gradient type == LINEAR → SetLinearGradient
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, UpdateFillGradient_LinearType_008, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    OHOS::Ace::Gradient gradient;
    auto& lg = gradient.GetLinearGradient();
    lg.x1 = Dimension(0.0);
    lg.y1 = Dimension(0.0);
    lg.x2 = Dimension(100.0);
    lg.y2 = Dimension(0.0);
    circle->fillState_.SetGradient(gradient);

    Size viewPort(200, 200);
    circle->UpdateFillGradient(viewPort);
    SUCCEED();
}

// ============================================================
// ============================================================

/**
 * @tc.name: SetBrushColor_NoFillColor_009
 * @tc.desc: imageComponentColor 无值 → 走 fillState_.GetColor() 路径
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, SetBrushColor_NoFillColor_009, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    circle->attributes_.fillState.SetColor(Color::BLUE);
    circle->attributes_.fillState.SetIsFillNone(false);

    RSBrush brush;
    circle->SetBrushColor(brush, false);
    SUCCEED();
}

/**
 * @tc.name: SetBrushColor_FillNone_010
 * @tc.desc: fillState_.IsFillNone() == true → 走 fillState_.GetColor() 路径
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, SetBrushColor_FillNone_010, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    circle->attributes_.fillState.SetColor(Color::GREEN);
    circle->attributes_.fillState.SetIsFillNone(true);

    RSBrush brush;
    circle->SetBrushColor(brush, true);
    SUCCEED();
}

// ============================================================
// ============================================================

/**
 * @tc.name: UpdateStrokeGradient_LinearType_011
 * @tc.desc: stroke gradient type == LINEAR → SetLinearGradient
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, UpdateStrokeGradient_LinearType_011, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    OHOS::Ace::Gradient gradient;
    auto& lg = gradient.GetLinearGradient();
    lg.x1 = Dimension(0.0);
    lg.y1 = Dimension(0.0);
    lg.x2 = Dimension(100.0);
    lg.y2 = Dimension(0.0);
    circle->attributes_.strokeState.SetGradient(gradient);

    Size viewPort(200, 200);
    circle->UpdateStrokeGradient(viewPort);
    SUCCEED();
}

// ============================================================
// ============================================================

/**
 * @tc.name: UpdateFillStyle_TransparentNoGradient_012
 * @tc.desc: color=nullopt + fillState_ color=TRANSPARENT + no gradient → return false
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, UpdateFillStyle_TransparentNoGradient_012, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    circle->fillState_.SetColor(Color::TRANSPARENT);

    auto result = circle->UpdateFillStyle(std::nullopt);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: UpdateFillStyle_GradientApiLt14_013
 * @tc.desc: API<14 + fillState_ 有 gradient → SetGradientStyle + return true
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, UpdateFillStyle_GradientApiLt14_013, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));

    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    OHOS::Ace::Gradient gradient;
    auto& lg = gradient.GetLinearGradient();
    lg.x1 = Dimension(0.0);
    lg.y1 = Dimension(0.0);
    lg.x2 = Dimension(100.0);
    lg.y2 = Dimension(0.0);
    gradient.ClearColors();
    gradient.AddColor(OHOS::Ace::GradientColor(Color::RED));
    gradient.AddColor(OHOS::Ace::GradientColor(Color::BLUE));
    circle->fillState_.SetGradient(gradient);

    auto result = circle->UpdateFillStyle(std::nullopt);
    EXPECT_TRUE(result);

    MockContainer::TearDown();
}

// ============================================================
// ============================================================

/**
 * @tc.name: SetGradientStyle_LinearType_014
 * @tc.desc: gradient type == LINEAR → CreateLinearGradient shader
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, SetGradientStyle_LinearType_014, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    OHOS::Ace::Gradient gradient;
    auto& lg = gradient.GetLinearGradient();
    lg.x1 = Dimension(0.0);
    lg.y1 = Dimension(0.0);
    lg.x2 = Dimension(100.0);
    lg.y2 = Dimension(0.0);
    gradient.ClearColors();
    gradient.AddColor(OHOS::Ace::GradientColor(Color::RED));
    gradient.AddColor(OHOS::Ace::GradientColor(Color::BLUE));
    circle->fillState_.SetGradient(gradient);

    auto result = circle->SetGradientStyle(1.0);
    EXPECT_TRUE(result);
}

// ============================================================
// ============================================================

/**
 * @tc.name: SetStrokeGradientStyle_LinearType_015
 * @tc.desc: stroke gradient type == LINEAR → CreateLinearGradient on pen
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, SetStrokeGradientStyle_LinearType_015, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    OHOS::Ace::Gradient gradient;
    auto& lg = gradient.GetLinearGradient();
    lg.x1 = Dimension(0.0);
    lg.y1 = Dimension(0.0);
    lg.x2 = Dimension(100.0);
    lg.y2 = Dimension(0.0);
    gradient.ClearColors();
    gradient.AddColor(OHOS::Ace::GradientColor(Color::GREEN));
    gradient.AddColor(OHOS::Ace::GradientColor(Color::BLUE));
    circle->attributes_.strokeState.SetGradient(gradient);

    circle->SetStrokeGradientStyle(1.0);
    SUCCEED();
}

// ============================================================
// ============================================================

/**
 * @tc.name: UpdateStrokeStyle_NoColorNoGradient_016
 * @tc.desc: colorFilter 无 + stroke color=TRANSPARENT + no gradient → return false
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, UpdateStrokeStyle_NoColorNoGradient_016, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    circle->attributes_.strokeState.SetColor(Color::TRANSPARENT);
    circle->attributes_.strokeState.SetLineWidth(Dimension(2.0));

    auto result = circle->UpdateStrokeStyle();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: UpdateStrokeStyle_WithGradient_017
 * @tc.desc: strokeState 有 gradient → SetStrokeGradientStyle
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, UpdateStrokeStyle_WithGradient_017, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    OHOS::Ace::Gradient gradient;
    auto& lg = gradient.GetLinearGradient();
    lg.x1 = Dimension(0.0);
    lg.y1 = Dimension(0.0);
    lg.x2 = Dimension(100.0);
    lg.y2 = Dimension(0.0);
    gradient.ClearColors();
    gradient.AddColor(OHOS::Ace::GradientColor(Color::RED));
    gradient.AddColor(OHOS::Ace::GradientColor(Color::BLUE));
    circle->attributes_.strokeState.SetGradient(gradient);
    circle->attributes_.strokeState.SetLineWidth(Dimension(2.0));

    auto result = circle->UpdateStrokeStyle();
    EXPECT_TRUE(result);
}

// ============================================================
// ============================================================

/**
 * @tc.name: UpdateLineDash_ApiGe14_Even_018
 * @tc.desc: API>=14 + 偶数个 dash → 不翻倍
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, UpdateLineDash_ApiGe14_Even_018, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    std::vector<double> dash = {5.0, 2.0, 3.0, 4.0};
    circle->attributes_.strokeState.SetLineDash(dash);

    circle->UpdateLineDash();
    SUCCEED();

    MockContainer::TearDown();
}

/**
 * @tc.name: UpdateLineDash_Empty_019
 * @tc.desc: lineDash 为空 → 不进入 if 块
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, UpdateLineDash_Empty_019, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    // lineDash 默认空
    circle->UpdateLineDash();
    SUCCEED();
}

// ============================================================
// ============================================================

/**
 * @tc.name: AddColorFilterEffect_WithMatrix_020
 * @tc.desc: colorFilter 有 matrix → 设置 matrix color filter
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, AddColorFilterEffect_WithMatrix_020, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    ImageColorFilter colorFilter;
    auto matrix = std::make_shared<std::vector<float>>(20, 0.0f);
    (*matrix)[0] = 1.0f;
    (*matrix)[6] = 1.0f;
    (*matrix)[12] = 1.0f;
    (*matrix)[18] = 1.0f;
    colorFilter.colorFilterMatrix_ = matrix;
    circle->SetColorFilter(colorFilter);

    RSPen pen;
    circle->AddColorFilterEffect(pen);
    SUCCEED();
}

// ============================================================
// ============================================================

/**
 * @tc.name: UpdateColorFilter_WithMatrix_021
 * @tc.desc: colorFilter 有 matrix → 设置 filter color filter
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, UpdateColorFilter_WithMatrix_021, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    ImageColorFilter colorFilter;
    auto matrix = std::make_shared<std::vector<float>>(20, 0.0f);
    (*matrix)[0] = 1.0f;
    (*matrix)[6] = 1.0f;
    (*matrix)[12] = 1.0f;
    (*matrix)[18] = 1.0f;
    colorFilter.colorFilterMatrix_ = matrix;
    circle->SetColorFilter(colorFilter);

    RSFilter filter;
    circle->UpdateColorFilter(filter);
    SUCCEED();
}

/**
 * @tc.name: UpdateColorFilter_NoColorFilter_022
 * @tc.desc: colorFilter 无值 → return
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, UpdateColorFilter_NoColorFilter_022, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    // 不设置 colorFilter

    RSFilter filter;
    circle->UpdateColorFilter(filter);
    SUCCEED();
}

// ============================================================
// ============================================================

/**
 * @tc.name: CreateMatrix4_Matrix6Values_023
 * @tc.desc: matrix(a,b,c,d,e,f) 6 值分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CreateMatrix4_Matrix6Values_023, TestSize.Level1)
{
    auto mat = SvgTransform::CreateMatrix4("matrix(1,0,0,1,10,20)");
    EXPECT_NEAR(mat.Get(0, 3), 10.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 3), 20.0, 1e-4);
}

/**
 * @tc.name: CreateMatrix4_EmptySegment_024
 * @tc.desc: 空段 → numVec.empty() → continue
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CreateMatrix4_EmptySegment_024, TestSize.Level1)
{
    auto mat = SvgTransform::CreateMatrix4(")");
    // 单位矩阵
    EXPECT_NEAR(mat.Get(0, 0), 1.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 1), 1.0, 1e-4);
}

/**
 * @tc.name: CreateMatrix4_RotateWithPivot_025
 * @tc.desc: rotate(angle,cx,cy) 带旋转中心
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CreateMatrix4_RotateWithPivot_025, TestSize.Level1)
{
    auto mat = SvgTransform::CreateMatrix4("rotate(90,50,50)");
    // 旋转 90 度绕 (50,50)
    EXPECT_NEAR(mat.Get(0, 0), 0.0, 1e-3);
    EXPECT_NEAR(mat.Get(0, 1), -1.0, 1e-3);
}

// ============================================================
// ============================================================

/**
 * @tc.name: CreateMatrixFromMap_TranslateScaleSkew_026
 * @tc.desc: map 含 translate/scale/skew → 各分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CreateMatrixFromMap_TranslateScaleSkew_026, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> transform;
    transform["translate"] = {10.0f, 20.0f};
    auto mat = SvgTransform::CreateMatrixFromMap(transform);
    EXPECT_NEAR(mat.Get(0, 3), 10.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 3), 20.0, 1e-4);

    transform.clear();
    transform["scale"] = {2.0f, 3.0f};
    mat = SvgTransform::CreateMatrixFromMap(transform);
    EXPECT_NEAR(mat.Get(0, 0), 2.0, 1e-4);
    EXPECT_NEAR(mat.Get(1, 1), 3.0, 1e-4);

    transform.clear();
    transform["skew"] = {0.5f, 0.3f};
    mat = SvgTransform::CreateMatrixFromMap(transform);
    // CreateSkew 入参为角度：tan(0.5°)=0.008727, tan(0.3°)=0.005236
    EXPECT_NEAR(mat.Get(0, 1), 0.008727, 1e-4);
    EXPECT_NEAR(mat.Get(1, 0), 0.005236, 1e-4);
}

/**
 * @tc.name: CreateMatrixFromMap_RotateWithPivot_027
 * @tc.desc: map 含 rotate 3 值 → ApplyRotationPivot
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CreateMatrixFromMap_RotateWithPivot_027, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> transform;
    transform["rotate"] = {90.0f, 50.0f, 50.0f};
    auto mat = SvgTransform::CreateMatrixFromMap(transform);
    EXPECT_NEAR(mat.Get(0, 0), 0.0, 1e-3);
}

/**
 * @tc.name: CreateMatrixFromMap_UnknownType_028
 * @tc.desc: map 含未知 type → continue
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CreateMatrixFromMap_UnknownType_028, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> transform;
    transform["unknown"] = {1.0f, 2.0f};
    auto mat = SvgTransform::CreateMatrixFromMap(transform);
    // 单位矩阵
    EXPECT_NEAR(mat.Get(0, 0), 1.0, 1e-4);
}

// ============================================================
// ============================================================

/**
 * @tc.name: CreateMap_TranslateSingleAndDouble_029
 * @tc.desc: translate 单值和双值分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CreateMap_TranslateSingleAndDouble_029, TestSize.Level1)
{
    auto map1 = SvgTransform::CreateMap("translate(10)");
    EXPECT_EQ(map1["translate"].size(), 3u);
    EXPECT_NEAR(map1["translate"][0], 10.0f, 1e-4);
    EXPECT_NEAR(map1["translate"][1], 0.0f, 1e-4);

    auto map2 = SvgTransform::CreateMap("translate(10,20)");
    EXPECT_EQ(map2["translate"].size(), 3u);
    EXPECT_NEAR(map2["translate"][0], 10.0f, 1e-4);
    EXPECT_NEAR(map2["translate"][1], 20.0f, 1e-4);
}

/**
 * @tc.name: CreateMap_ScaleSingleAndDouble_030
 * @tc.desc: scale 单值和双值分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CreateMap_ScaleSingleAndDouble_030, TestSize.Level1)
{
    auto map1 = SvgTransform::CreateMap("scale(2)");
    EXPECT_EQ(map1["scale"].size(), 3u);
    EXPECT_NEAR(map1["scale"][0], 2.0f, 1e-4);
    EXPECT_NEAR(map1["scale"][1], 2.0f, 1e-4);

    auto map2 = SvgTransform::CreateMap("scale(2,3)");
    EXPECT_NEAR(map2["scale"][0], 2.0f, 1e-4);
    EXPECT_NEAR(map2["scale"][1], 3.0f, 1e-4);
}

/**
 * @tc.name: CreateMap_RotateSingleAndTriple_031
 * @tc.desc: rotate 单值和 3 值分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CreateMap_RotateSingleAndTriple_031, TestSize.Level1)
{
    auto map1 = SvgTransform::CreateMap("rotate(45)");
    EXPECT_EQ(map1["rotate"].size(), 1u);
    EXPECT_NEAR(map1["rotate"][0], 45.0f, 1e-4);

    auto map2 = SvgTransform::CreateMap("rotate(45,50,60)");
    EXPECT_EQ(map2["rotate"].size(), 3u);
    EXPECT_NEAR(map2["rotate"][0], 45.0f, 1e-4);
    EXPECT_NEAR(map2["rotate"][1], 50.0f, 1e-4);
    EXPECT_NEAR(map2["rotate"][2], 60.0f, 1e-4);
}

/**
 * @tc.name: CreateMap_SkewXSkewY_Merge_032
 * @tc.desc: skewX + skewY 合并到 skew 键
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CreateMap_SkewXSkewY_Merge_032, TestSize.Level1)
{
    auto map1 = SvgTransform::CreateMap("skewX(30)");
    EXPECT_EQ(map1["skew"].size(), 2u);
    EXPECT_NEAR(map1["skew"][0], 30.0f, 1e-4);
    EXPECT_NEAR(map1["skew"][1], 0.0f, 1e-4);

    auto map2 = SvgTransform::CreateMap("skewY(20)");
    EXPECT_NEAR(map2["skew"][0], 0.0f, 1e-4);
    EXPECT_NEAR(map2["skew"][1], 20.0f, 1e-4);

    // skewX + skewY 合并
    auto map3 = SvgTransform::CreateMap("skewX(30) skewY(20)");
    EXPECT_NEAR(map3["skew"][0], 30.0f, 1e-4);
    EXPECT_NEAR(map3["skew"][1], 20.0f, 1e-4);
}

/**
 * @tc.name: CreateMap_Matrix6Values_033
 * @tc.desc: matrix(a,b,c,d,e,f) 6 值分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CreateMap_Matrix6Values_033, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap("matrix(1,0,0,1,10,20)");
    EXPECT_EQ(map["matrix"].size(), 6u);
    EXPECT_NEAR(map["matrix"][4], 10.0f, 1e-4);
    EXPECT_NEAR(map["matrix"][5], 20.0f, 1e-4);
}

/**
 * @tc.name: CreateMap_EmptySegment_034
 * @tc.desc: 空段 → numVec.empty() → continue
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CreateMap_EmptySegment_034, TestSize.Level1)
{
    auto map = SvgTransform::CreateMap(")");
    EXPECT_TRUE(map.empty());
}

// ============================================================
// ============================================================

/**
 * @tc.name: AlignmentValues_ScaleAndSkew_035
 * @tc.desc: scale fromSize=0/1 + skewX fromSize=0
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, AlignmentValues_ScaleAndSkew_035, TestSize.Level1)
{
    std::vector<float> from, to;
    // scale: from 空 → {0,0}
    from.clear();
    to = {2.0f};
    auto result = SvgTransform::AlignmentValues("scale", from, to);
    EXPECT_TRUE(result);
    EXPECT_EQ(from.size(), 2u);
    EXPECT_EQ(to.size(), 2u);

    // scale: from 1 值 → push_back
    from = {1.0f};
    to = {3.0f};
    result = SvgTransform::AlignmentValues("scale", from, to);
    EXPECT_TRUE(result);
    EXPECT_EQ(from.size(), 2u);

    // skewX: from 空 → {0}
    from.clear();
    to = {30.0f};
    result = SvgTransform::AlignmentValues("skewX", from, to);
    EXPECT_TRUE(result);
    EXPECT_EQ(from.size(), 1u);
}

/**
 * @tc.name: AlignmentValues_TranslateAndRotate_036
 * @tc.desc: translate fromSize=0/1 + rotate fromSize=0/<3
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, AlignmentValues_TranslateAndRotate_036, TestSize.Level1)
{
    std::vector<float> from, to;
    // translate: from 空
    from.clear();
    to = {10.0f};
    auto result = SvgTransform::AlignmentValues("translate", from, to);
    EXPECT_TRUE(result);
    EXPECT_EQ(from.size(), 2u);
    EXPECT_EQ(to.size(), 2u);

    // rotate: from 空
    from.clear();
    to = {45.0f};
    result = SvgTransform::AlignmentValues("rotate", from, to);
    EXPECT_TRUE(result);
    EXPECT_EQ(from.size(), 3u);
    EXPECT_EQ(to.size(), 3u);

    // rotate: from 1 值 (<3)
    from = {30.0f};
    to = {60.0f};
    result = SvgTransform::AlignmentValues("rotate", from, to);
    EXPECT_TRUE(result);
    EXPECT_EQ(from.size(), 3u);
}

/**
 * @tc.name: AlignmentValues_UnknownType_037
 * @tc.desc: 未知 type → return false
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, AlignmentValues_UnknownType_037, TestSize.Level1)
{
    std::vector<float> from = {1.0f}, to = {2.0f};
    auto result = SvgTransform::AlignmentValues("bogus", from, to);
    EXPECT_FALSE(result);
}

// ============================================================
// ============================================================

/**
 * @tc.name: AlignmentFrame_AllTypes_038
 * @tc.desc: scale/translate/rotate/skewX/unknown frame 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, AlignmentFrame_AllTypes_038, TestSize.Level1)
{
    std::vector<float> frame;
    // size=0 → return false
    auto result = SvgTransform::AlignmentFrame("scale", frame);
    EXPECT_FALSE(result);

    // scale size=1 → push_back
    frame = {2.0f};
    result = SvgTransform::AlignmentFrame("scale", frame);
    EXPECT_TRUE(result);
    EXPECT_EQ(frame.size(), 2u);

    // translate size=1 → push_back 0
    frame = {10.0f};
    result = SvgTransform::AlignmentFrame("translate", frame);
    EXPECT_TRUE(result);
    EXPECT_EQ(frame.size(), 2u);

    // rotate size<3 → 扩展到 3
    frame = {45.0f};
    result = SvgTransform::AlignmentFrame("rotate", frame);
    EXPECT_TRUE(result);
    EXPECT_EQ(frame.size(), 3u);

    // skewX → 不做处理
    frame = {30.0f};
    result = SvgTransform::AlignmentFrame("skewX", frame);
    EXPECT_TRUE(result);

    // unknown → return false
    frame = {1.0f};
    result = SvgTransform::AlignmentFrame("bogus", frame);
    EXPECT_FALSE(result);
}

// ============================================================
// ============================================================

/**
 * @tc.name: SetProperty_AllTypes_039
 * @tc.desc: scale/translate/rotate/skewX/skewY/unknown 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, SetProperty_AllTypes_039, TestSize.Level1)
{
    std::map<std::string, std::vector<float>> attrs;
    std::vector<float> from, to;

    // scale
    from = {1.0f, 1.0f};
    to = {2.0f, 3.0f};
    auto result = SvgTransform::SetProperty("scale", from, to, 0.5, attrs);
    EXPECT_TRUE(result);
    EXPECT_NEAR(attrs["scale"][0], 1.5f, 1e-4);

    // translate
    attrs.clear();
    from = {0.0f, 0.0f};
    to = {100.0f, 200.0f};
    result = SvgTransform::SetProperty("translate", from, to, 0.5, attrs);
    EXPECT_TRUE(result);

    // rotate
    attrs.clear();
    from = {0.0f, 0.0f, 0.0f};
    to = {90.0f, 50.0f, 50.0f};
    result = SvgTransform::SetProperty("rotate", from, to, 0.5, attrs);
    EXPECT_TRUE(result);

    // skewX (no existing skew)
    attrs.clear();
    from = {0.0f};
    to = {30.0f};
    result = SvgTransform::SetProperty("skewX", from, to, 0.5, attrs);
    EXPECT_TRUE(result);

    // skewX (with existing skew)
    attrs["skew"] = {10.0f, 0.0f};
    result = SvgTransform::SetProperty("skewX", from, to, 0.5, attrs);
    EXPECT_TRUE(result);
    EXPECT_NEAR(attrs["skew"][0], 15.0f, 1e-4);

    // skewY (no existing skew)
    attrs.clear();
    from = {0.0f};
    to = {20.0f};
    result = SvgTransform::SetProperty("skewY", from, to, 0.5, attrs);
    EXPECT_TRUE(result);

    // unknown → return false
    result = SvgTransform::SetProperty("bogus", from, to, 0.5, attrs);
    EXPECT_FALSE(result);
}

// ============================================================
// ============================================================

/**
 * @tc.name: GetLineCapStyle_AllValues_040
 * @tc.desc: round/square/default(butt) 三枚举
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, GetLineCapStyle_AllValues_040, TestSize.Level1)
{
    auto round = SvgAttributesParser::GetLineCapStyle("round");
    EXPECT_EQ(round, LineCapStyle::ROUND);

    auto square = SvgAttributesParser::GetLineCapStyle("square");
    EXPECT_EQ(square, LineCapStyle::SQUARE);

    auto butt = SvgAttributesParser::GetLineCapStyle("butt");
    EXPECT_EQ(butt, LineCapStyle::BUTT);

    auto unknown = SvgAttributesParser::GetLineCapStyle("xyz");
    EXPECT_EQ(unknown, LineCapStyle::BUTT);
}

// ============================================================
// ============================================================

/**
 * @tc.name: GetLineJoinStyle_AllValues_041
 * @tc.desc: bevel/round/default(miter) 三枚举
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, GetLineJoinStyle_AllValues_041, TestSize.Level1)
{
    auto bevel = SvgAttributesParser::GetLineJoinStyle("bevel");
    EXPECT_EQ(bevel, LineJoinStyle::BEVEL);

    auto round = SvgAttributesParser::GetLineJoinStyle("round");
    EXPECT_EQ(round, LineJoinStyle::ROUND);

    auto miter = SvgAttributesParser::GetLineJoinStyle("miter");
    EXPECT_EQ(miter, LineJoinStyle::MITER);

    auto unknown = SvgAttributesParser::GetLineJoinStyle("xyz");
    EXPECT_EQ(unknown, LineJoinStyle::MITER);
}

// ============================================================
// ============================================================

/**
 * @tc.name: StringToDimensionWithUnitSvg_Units_042
 * @tc.desc: %/px/vp/fp/lpx/纯数字/unknown 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, StringToDimensionWithUnitSvg_Units_042, TestSize.Level1)
{
    Dimension dim;
    SvgAttributesParser::StringToDimensionWithUnitSvg("50%", dim);
    EXPECT_EQ(dim.Unit(), DimensionUnit::PERCENT);
    EXPECT_NEAR(dim.Value(), 0.5, 1e-4);

    dim = Dimension();
    SvgAttributesParser::StringToDimensionWithUnitSvg("100px", dim);
    EXPECT_EQ(dim.Unit(), DimensionUnit::PX);

    dim = Dimension();
    SvgAttributesParser::StringToDimensionWithUnitSvg("50vp", dim);
    EXPECT_EQ(dim.Unit(), DimensionUnit::VP);

    dim = Dimension();
    SvgAttributesParser::StringToDimensionWithUnitSvg("20fp", dim);
    EXPECT_EQ(dim.Unit(), DimensionUnit::FP);

    dim = Dimension();
    SvgAttributesParser::StringToDimensionWithUnitSvg("30lpx", dim);
    EXPECT_EQ(dim.Unit(), DimensionUnit::LPX);

    dim = Dimension();
    SvgAttributesParser::StringToDimensionWithUnitSvg("42", dim);
    EXPECT_EQ(dim.Unit(), DimensionUnit::PX);
    EXPECT_NEAR(dim.Value(), 42.0, 1e-4);
}

/**
 * @tc.name: StringToDimensionWithUnitSvg_AutoAndInvalid_043
 * @tc.desc: auto → return; 非法 → return
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, StringToDimensionWithUnitSvg_AutoAndInvalid_043, TestSize.Level1)
{
    Dimension dim(99.0);
    SvgAttributesParser::StringToDimensionWithUnitSvg("auto", dim);
    EXPECT_NEAR(dim.Value(), 99.0, 1e-4); // 不变

    dim = Dimension(88.0);
    SvgAttributesParser::StringToDimensionWithUnitSvg("abc", dim);
    EXPECT_NEAR(dim.Value(), 88.0, 1e-4); // 不变
}

// ============================================================
// ============================================================

/**
 * @tc.name: CheckColorAlpha_ValidRgba_044
 * @tc.desc: rgba(r,g,b,a) 合法 → return true
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CheckColorAlpha_ValidRgba_044, TestSize.Level1)
{
    Color result;
    auto ok = SvgAttributesParser::CheckColorAlpha("rgba(255,128,0,0.5)", result);
    EXPECT_TRUE(ok);
}

/**
 * @tc.name: CheckColorAlpha_TooLongDigits_045
 * @tc.desc: 数字位超长 → LOGW + return false
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CheckColorAlpha_TooLongDigits_045, TestSize.Level1)
{
    Color result;
    // RGB 超 3 位
    auto ok = SvgAttributesParser::CheckColorAlpha("rgba(1234,128,0,0.5)", result);
    EXPECT_FALSE(ok);
}

/**
 * @tc.name: CheckColorAlpha_NotMatch_046
 * @tc.desc: 不匹配 rgba 格式 → return false
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, CheckColorAlpha_NotMatch_046, TestSize.Level1)
{
    Color result;
    auto ok = SvgAttributesParser::CheckColorAlpha("not-a-color", result);
    EXPECT_FALSE(ok);
}

// ============================================================
// ============================================================

/**
 * @tc.name: GetTransformOrigin_OneTwoThreeParams_047
 * @tc.desc: 1/2/3 个参数分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, GetTransformOrigin_OneTwoThreeParams_047, TestSize.Level1)
{
    // 空 → (0,0)
    auto result0 = SvgAttributesParser::GetTransformOrigin("");
    EXPECT_NEAR(result0.first.Value(), 0.0, 1e-4);

    // 1 个参数
    auto result1 = SvgAttributesParser::GetTransformOrigin("10px");
    EXPECT_NEAR(result1.first.Value(), 10.0, 1e-4);

    // 2 个参数
    auto result2 = SvgAttributesParser::GetTransformOrigin("10px 20px");
    EXPECT_NEAR(result2.first.Value(), 10.0, 1e-4);
    EXPECT_NEAR(result2.second.Value(), 20.0, 1e-4);

    // 3 个参数（也走 size==2||3 分支）
    auto result3 = SvgAttributesParser::GetTransformOrigin("10px 20px 30px");
    EXPECT_NEAR(result3.first.Value(), 10.0, 1e-4);
}

// ============================================================
// ============================================================

/**
 * @tc.name: GetTransformInfo_ValidMultiSegment_048
 * @tc.desc: 多段合法 transform → transformVec 多元素
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, GetTransformInfo_ValidMultiSegment_048, TestSize.Level1)
{
    auto vec = SvgAttributesParser::GetTransformInfo("translate(10,20) rotate(45) scale(2)");
    EXPECT_EQ(vec.size(), 3u);
    // svg_attributes_parser.h::TransformInfo{funcType, paramVec}
    EXPECT_EQ(vec[0].funcType, "translate");
    EXPECT_EQ(vec[1].funcType, "rotate");
    EXPECT_EQ(vec[2].funcType, "scale");
}

/**
 * @tc.name: GetTransformInfo_EmptyAndUnbalanced_049
 * @tc.desc: 空串 / 不平衡括号 → 返回空
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, GetTransformInfo_EmptyAndUnbalanced_049, TestSize.Level1)
{
    auto vec1 = SvgAttributesParser::GetTransformInfo("");
    EXPECT_TRUE(vec1.empty());

    auto vec2 = SvgAttributesParser::GetTransformInfo("translate(10,20");
    EXPECT_TRUE(vec2.empty());
}

/**
 * @tc.name: GetTransformInfo_InvalidFuncType_050
 * @tc.desc: 非法 funcType → 返回空
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, GetTransformInfo_InvalidFuncType_050, TestSize.Level1)
{
    auto vec = SvgAttributesParser::GetTransformInfo("bogus(10,20)");
    EXPECT_TRUE(vec.empty());
}

/**
 * @tc.name: GetTransformInfo_EmptyParams_051
 * @tc.desc: 参数为空 → 返回空
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, GetTransformInfo_EmptyParams_051, TestSize.Level1)
{
    auto vec = SvgAttributesParser::GetTransformInfo("translate()");
    EXPECT_TRUE(vec.empty());
}

// ============================================================
// ============================================================

/**
 * @tc.name: ParseSvgMeetOrSlice_MeetAndSlice_052
 * @tc.desc: meet/slice/unknown 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, ParseSvgMeetOrSlice_MeetAndSlice_052, TestSize.Level1)
{
    auto meet = SvgAttributesParser::ParseSvgMeetOrSlice("meet");
    EXPECT_EQ(meet, SvgMeetOrSlice::MEET);

    auto slice = SvgAttributesParser::ParseSvgMeetOrSlice("slice");
    EXPECT_EQ(slice, SvgMeetOrSlice::SLICE);

    auto unknown = SvgAttributesParser::ParseSvgMeetOrSlice("bogus");
    EXPECT_EQ(unknown, SvgMeetOrSlice::MEET); // 默认
}

// ============================================================
// 二十七、svg_attributes_parser.cpp — IsBalanced / ConvertParamToDouble
// ============================================================

/**
 * @tc.name: IsBalanced_ViaGetTransformInfo_053
 * @tc.desc: 通过 GetTransformInfo 间接覆盖 IsBalanced 平衡/不平衡分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, IsBalanced_ViaGetTransformInfo_053, TestSize.Level1)
{
    // 平衡
    auto vec1 = SvgAttributesParser::GetTransformInfo("translate(10,20)");
    EXPECT_EQ(vec1.size(), 1u);

    // 不平衡（多右括号）
    auto vec2 = SvgAttributesParser::GetTransformInfo("translate(10,20))");
    // IsBalanced 返回 true（因为最后 stack 为空），但解析可能产生空段
    // 不平衡（少右括号）
    auto vec3 = SvgAttributesParser::GetTransformInfo("translate(10,20");
    EXPECT_TRUE(vec3.empty());
}

/**
 * @tc.name: ConvertParamToDouble_ViaGetTransformInfo_054
 * @tc.desc: 通过 GetTransformInfo 间接覆盖 ConvertParamToDouble 合法/非法分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, ConvertParamToDouble_ViaGetTransformInfo_054, TestSize.Level1)
{
    // 合法数字
    auto vec1 = SvgAttributesParser::GetTransformInfo("translate(10,20)");
    EXPECT_EQ(vec1.size(), 1u);
    EXPECT_EQ(vec1[0].paramVec.size(), 2u);

    // 含 % → ConvertParamToDouble 返回 false → 整体返回空
    auto vec2 = SvgAttributesParser::GetTransformInfo("translate(10%,20)");
    EXPECT_TRUE(vec2.empty());

    // 非数字 → ConvertParamToDouble 返回 false
    auto vec3 = SvgAttributesParser::GetTransformInfo("translate(abc,20)");
    EXPECT_TRUE(vec3.empty());
}

// ============================================================
// ============================================================

/**
 * @tc.name: ComputeScale_MeetAndSlice_055
 * @tc.desc: meet → min, slice → max, align_none → 独立缩放
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, ComputeScale_MeetAndSlice_055, TestSize.Level1)
{
    Size viewBox(100, 50);
    Size viewPort(200, 200);
    float scaleX = 0, scaleY = 0;

    // MEET → min(2, 4) = 2
    SvgPreserveAspectRatio parMeet;
    parMeet.meetOrSlice = SvgMeetOrSlice::MEET;
    parMeet.svgAlign = SvgAlign::ALIGN_XMID_YMID;
    SvgAttributesParser::ComputeScale(viewBox, viewPort, parMeet, scaleX, scaleY);
    EXPECT_NEAR(scaleX, 2.0f, 1e-4);
    EXPECT_NEAR(scaleY, 2.0f, 1e-4);

    // SLICE → max(2, 4) = 4
    scaleX = 0; scaleY = 0;
    SvgPreserveAspectRatio parSlice;
    parSlice.meetOrSlice = SvgMeetOrSlice::SLICE;
    parSlice.svgAlign = SvgAlign::ALIGN_XMID_YMID;
    SvgAttributesParser::ComputeScale(viewBox, viewPort, parSlice, scaleX, scaleY);
    EXPECT_NEAR(scaleX, 4.0f, 1e-4);

    // ALIGN_NONE → 独立缩放
    scaleX = 0; scaleY = 0;
    SvgPreserveAspectRatio parNone;
    parNone.svgAlign = SvgAlign::ALIGN_NONE;
    SvgAttributesParser::ComputeScale(viewBox, viewPort, parNone, scaleX, scaleY);
    EXPECT_NEAR(scaleX, 2.0f, 1e-4);
    EXPECT_NEAR(scaleY, 4.0f, 1e-4);
}

/**
 * @tc.name: ComputeScale_InvalidViewBox_056
 * @tc.desc: viewBox 无效 → 直接 return
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicTransformCoverageTestNg, ComputeScale_InvalidViewBox_056, TestSize.Level1)
{
    Size viewBox(0, 0); // 无效
    Size viewPort(200, 200);
    float scaleX = 1.0f, scaleY = 1.0f;
    SvgPreserveAspectRatio par;
    SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
    EXPECT_NEAR(scaleX, 1.0f, 1e-4); // 不变
}

} // namespace OHOS::Ace::NG
