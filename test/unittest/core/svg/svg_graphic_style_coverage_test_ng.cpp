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

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {

// 用于 OnDraw / UpdateFillGradient / UpdateStrokeGradient 的完整 SVG markup
const std::string SVG_GRADIENT_STROKE_FILL =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<defs>"
    "<linearGradient id=\"lg1\" x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"0%\">"
    "<stop offset=\"0%\" style=\"stop-color:rgb(255,255,0);stop-opacity:1\"/>"
    "<stop offset=\"100%\" style=\"stop-color:rgb(255,0,0);stop-opacity:1\"/>"
    "</linearGradient>"
    "<radialGradient id=\"rg1\" cx=\"50%\" cy=\"50%\" r=\"50%\" fx=\"30%\" fy=\"30%\">"
    "<stop offset=\"0%\" style=\"stop-color:rgb(255,255,255);stop-opacity:0\"/>"
    "<stop offset=\"100%\" style=\"stop-color:rgb(0,0,255);stop-opacity:1\"/>"
    "</radialGradient>"
    "</defs>"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#lg1)\" stroke=\"url(#rg1)\" "
    "stroke-width=\"3\" stroke-dasharray=\"5,2\" stroke-linecap=\"round\" stroke-linejoin=\"round\"/>"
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

// 辅助：创建 circle 节点并绑定 svgContext
RefPtr<SvgCircle> CreateCircleWithContext(RefPtr<SvgContext>& svgContext)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);
    return circle;
}


} // namespace

class SvgGraphicStyleCoverageTestNg : public testing::Test {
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
 * @tc.name: UpdateFillStyle_HrefPattern_003
 * @tc.desc: API≥14 + fillState_ href 指向 SvgPattern → CheckHrefPattern true → set color TRANSPARENT
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, UpdateFillStyle_HrefPattern_003, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    // 注册一个 SvgPattern 节点到 context
    auto patternNode = SvgPattern::Create();
    svgContext->Push("pat1", patternNode);
    circle->svgContext_ = svgContext;
    circle->fillState_.SetHref("pat1");
    circle->fillState_.SetColor(Color::RED);

    auto result = circle->UpdateFillStyle(std::nullopt);
    EXPECT_TRUE(result);
    // CheckHrefPattern 为 true 时，fillState_ color 被设为 TRANSPARENT
    EXPECT_EQ(circle->fillState_.GetColor(), Color::TRANSPARENT);

    MockContainer::TearDown();
}

/**
 * @tc.name: UpdateFillStyle_PlaceholderColor_004
 * @tc.desc: fillColor.IsPlaceholder() → true 分支，走 SetPlaceholder 路径
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, UpdateFillStyle_PlaceholderColor_004, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    // 设置 fillState_ color 为 placeholder 颜色
    Color phColor(ColorPlaceholder::SURFACE);
    circle->fillState_.SetColor(phColor);

    auto result = circle->UpdateFillStyle(std::nullopt);
    EXPECT_TRUE(result);

    MockContainer::TearDown();
}

/**
 * @tc.name: UpdateLineDash_ApiLt14Even_005
 * @tc.desc: API<14 + 偶数个 dash → 旧路径 intervals[lineDashState.size()]
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, UpdateLineDash_ApiLt14Even_005, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));

    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    circle->SetAttr("stroke-dasharray", "5,2,3,4");
    circle->SetAttr("stroke-width", "2px");

    circle->UpdateLineDash();
    // 不崩溃即通过
    SUCCEED();

    MockContainer::TearDown();
}

/**
 * @tc.name: UpdateLineDash_ApiGe14Odd_006
 * @tc.desc: API≥14 + 奇数个 dash → intervalsLen 翻倍
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, UpdateLineDash_ApiGe14Odd_006, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    circle->SetAttr("stroke-dasharray", "5,2,3");
    circle->SetAttr("stroke-width", "2px");

    circle->UpdateLineDash();
    SUCCEED();

    MockContainer::TearDown();
}

/**
 * @tc.name: UpdateLineDash_TooLarge_007
 * @tc.desc: dash size > MAX_LINE_DASH_SIZE → LOGW + return
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, UpdateLineDash_TooLarge_007, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    std::vector<double> largeDash(2000, 5.0);
    circle->attributes_.strokeState.SetLineDash(largeDash);

    circle->UpdateLineDash();
    SUCCEED();

    MockContainer::TearDown();
}

/**
 * @tc.name: OnDrawLengthRule_InvalidPath_008
 * @tc.desc: AsPath 返回无效 path → !path.IsValid() → return
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, OnDrawLengthRule_InvalidPath_008, TestSize.Level1)
{
    // 创建一个没有几何数据的 circle（cx/cy/r 均为 0），AsPath 可能返回无效 path
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));

    Rect containerRect(0, 0, 0, 0);
    Size viewPort(0, 0);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    circle->OnDraw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: OnDrawLengthRule_FillAndStroke_009
 * @tc.desc: fillType != NONE + strokeType != NONE + lineWidth > 0 → 走 OnGraphicFill 和 OnGraphicStroke
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, OnDrawLengthRule_FillAndStroke_009, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_GRADIENT_STROKE_FILL);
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
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));

    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    graphicNode->OnDraw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: AddColorFilterEffect_NoDrawing_017
 * @tc.desc: colorFilter 有值但 colorFilterDrawing_ 为空 → return
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, AddColorFilterEffect_NoDrawing_017, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    // 设置 colorFilter 有值但无 matrix 且无 drawing
    ImageColorFilter colorFilter;
    // colorFilterMatrix_ 为空，colorFilterDrawing_ 也为空
    circle->SetColorFilter(colorFilter);

    RSPen pen;
    circle->AddColorFilterEffect(pen);
    SUCCEED();
}

/**
 * @tc.name: UpdateColorFilter_NoDrawing_018
 * @tc.desc: colorFilter 有值但 colorFilterDrawing_ 为空 → return
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, UpdateColorFilter_NoDrawing_018, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    ImageColorFilter colorFilter;
    // 无 matrix，无 drawing
    circle->SetColorFilter(colorFilter);

    RSFilter filter;
    circle->UpdateColorFilter(filter);
    SUCCEED();
}

/**
 * @tc.name: GetHrefType_Pattern_019
 * @tc.desc: href 指向 SvgPattern → 返回 PaintType::PATTERN
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, GetHrefType_Pattern_019, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_GRADIENT_STROKE_FILL);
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

    auto svgContext = root->svgContext_.Upgrade();
    ASSERT_NE(svgContext, nullptr);
    // 注册 SvgPattern 节点
    auto patternNode = SvgPattern::Create();
    svgContext->Push("pat1", patternNode);
    graphicNode->svgContext_ = svgContext;

    auto hrefType = graphicNode->GetHrefType("pat1");
    EXPECT_EQ(hrefType, PaintType::PATTERN);
}

/**
 * @tc.name: GetHrefType_UnknownType_020
 * @tc.desc: href 指向非 Pattern/LinearGradient/RadialGradient 节点 → 返回 PaintType::NONE
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, GetHrefType_UnknownType_020, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_GRADIENT_STROKE_FILL);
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

    auto svgContext = root->svgContext_.Upgrade();
    ASSERT_NE(svgContext, nullptr);
    // 注册一个 SvgRect（非 gradient/pattern）
    auto rectNode = SvgRect::Create();
    svgContext->Push("rect1", rectNode);
    graphicNode->svgContext_ = svgContext;

    auto hrefType = graphicNode->GetHrefType("rect1");
    EXPECT_EQ(hrefType, PaintType::NONE);
}

/**
 * @tc.name: SetBrushColor_PlaceholderColor_023
 * @tc.desc: imageComponentColor 为 placeholder → 走 SetPlaceholder 路径
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, SetBrushColor_PlaceholderColor_023, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    // 设置 fillColor 为 placeholder 颜色
    svgContext->SetFillColor(Color(ColorPlaceholder::SURFACE));
    circle->attributes_.fillState.SetColor(Color::RED);
    circle->attributes_.fillState.SetIsFillNone(false);

    RSBrush brush;
    circle->SetBrushColor(brush, true);
    SUCCEED();
}

/**
 * @tc.name: UpdateStrokeStyle_LineCapJoin_029
 * @tc.desc: 覆盖 UpdateStrokeStyle 中 FLAT_CAP + MITER_JOIN 的 else 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, UpdateStrokeStyle_LineCapJoin_029, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    circle->attributes_.strokeState.SetColor(Color::BLUE);
    circle->attributes_.strokeState.SetLineWidth(Dimension(2.0));
    circle->attributes_.strokeState.SetLineCap(LineCapStyle::BUTT); // → FLAT_CAP
    circle->attributes_.strokeState.SetLineJoin(LineJoinStyle::MITER); // → MITER_JOIN

    auto result = circle->UpdateStrokeStyle();
    EXPECT_TRUE(result);
    // FLAT_CAP + MITER_JOIN else 分支已覆盖
    SUCCEED();
}

/**
 * @tc.name: OnDrawSize_HrefFill_030
 * @tc.desc: OnDraw(canvas, Size, color) + fillState_ href 非空 + API≥14 → pattern 路径
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, OnDrawSize_HrefFill_030, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    auto svgDom = ParseSvgMarkup(SVG_GRADIENT_STROKE_FILL);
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
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));

    Size viewPort(200, 200);
    graphicNode->OnDraw(mockCanvas, viewPort, std::nullopt);

    MockContainer::TearDown();
    SUCCEED();
}

/**
 * @tc.name: UpdateFillStyle_OverrideColorPlaceholder_032
 * @tc.desc: 传入 override color 为 placeholder → 走 placeholder 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, UpdateFillStyle_OverrideColorPlaceholder_032, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);
    circle->fillState_.SetColor(Color::RED);

    // 传入 placeholder color 作为 override
    Color phColor(ColorPlaceholder::ACCENT);
    auto result = circle->UpdateFillStyle(phColor);
    EXPECT_TRUE(result);

    MockContainer::TearDown();
}

/**
 * @tc.name: UpdateStrokeStyle_ColorFilter_033
 * @tc.desc: strokeState 有 colorFilter matrix → UpdateColorFilter 设置 filter
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, UpdateStrokeStyle_ColorFilter_033, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    circle->attributes_.strokeState.SetColor(Color::BLUE);
    circle->attributes_.strokeState.SetLineWidth(Dimension(2.0));

    ImageColorFilter colorFilter;
    auto matrix = std::make_shared<std::vector<float>>(20, 0.0f);
    (*matrix)[0] = 1.0f;
    (*matrix)[6] = 1.0f;
    (*matrix)[12] = 1.0f;
    (*matrix)[18] = 1.0f;
    colorFilter.colorFilterMatrix_ = matrix;
    circle->SetColorFilter(colorFilter);

    auto result = circle->UpdateStrokeStyle();
    EXPECT_TRUE(result);
}

/**
 * @tc.name: SetPenStyle_DashOdd_034
 * @tc.desc: SetPenStyle 中 dasharray 奇数个 → intervalsLen 翻倍
 * @tc.type: FUNC
 */
HWTEST_F(SvgGraphicStyleCoverageTestNg, SetPenStyle_DashOdd_034, TestSize.Level1)
{
    RefPtr<SvgContext> svgContext;
    auto circle = CreateCircleWithContext(svgContext);

    circle->SetAttr("stroke-width", "2px");
    circle->SetAttr("stroke-dasharray", "5,2,3"); // 奇数个

    RSPen pen;
    circle->SetPenStyle(pen);
    SUCCEED();
}

} // namespace OHOS::Ace::NG
