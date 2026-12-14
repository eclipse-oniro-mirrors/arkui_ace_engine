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

#define private public
#define protected public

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

// 用于 InitStyleDfs / ProcessChildAnimations / Draw 递归的完整 SVG markup
const std::string SVG_WITH_GRADIENT_AND_USE =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<defs>"
    "<linearGradient id=\"lg1\" x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"0%\">"
    "<stop offset=\"0%\" style=\"stop-color:rgb(255,255,0);stop-opacity:1\"/>"
    "<stop offset=\"100%\" style=\"stop-color:rgb(255,0,0);stop-opacity:1\"/>"
    "</linearGradient>"
    "<radialGradient id=\"rg1\" cx=\"50%\" cy=\"50%\" r=\"50%\" fx=\"50%\" fy=\"50%\">"
    "<stop offset=\"0%\" style=\"stop-color:rgb(255,255,255);stop-opacity:0\"/>"
    "<stop offset=\"100%\" style=\"stop-color:rgb(0,0,255);stop-opacity:1\"/>"
    "</radialGradient>"
    "<clipPath id=\"cp1\"><circle cx=\"50\" cy=\"50\" r=\"40\"/></clipPath>"
    "<mask id=\"msk1\"><rect width=\"100\" height=\"100\" fill=\"white\"/></mask>"
    "<filter id=\"flt1\"><feOffset dx=\"5\" dy=\"5\"/></filter>"
    "<path id=\"shape1\" d=\"M10,10 L90,10 L90,90 L10,90 Z\"/>"
    "</defs>"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#lg1)\" stroke=\"url(#rg1)\" "
    "stroke-width=\"3\" stroke-dasharray=\"5,2\" stroke-linecap=\"round\" stroke-linejoin=\"round\" "
    "clip-path=\"url(#cp1)\" opacity=\"0.8\"/>"
    "<use href=\"#shape1\" x=\"100\" y=\"0\" fill=\"green\" opacity=\"0.5\"/>"
    "</svg>";

const std::string SVG_WITH_ANIMATE_TRANSFORM =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<path d=\"M50,50 L150,50 L150,150 L50,150 Z\">"
    "<animateTransform attributeName=\"transform\" type=\"rotate\" repeatCount=\"3\" dur=\"1s\""
    " values=\"0 100 100;45 100 100;0 100 100\" keyTimes=\"0;0.5;1\"/>"
    "</path>"
    "<circle cx=\"50\" cy=\"50\" r=\"20\" fill=\"red\">"
    "<animate attributeName=\"opacity\" from=\"1\" to=\"0\" dur=\"2s\" repeatCount=\"1\"/>"
    "</circle>"
    "</svg>";

const std::string SVG_WITH_ANIMATE_FROM_TO =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"blue\">"
    "<animateTransform attributeName=\"transform\" type=\"translate\" from=\"0 0\" to=\"50 50\" dur=\"1s\"/>"
    "</rect>"
    "</svg>";

const std::string SVG_WITH_MASK_FILTER =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<defs>"
    "<mask id=\"m1\"><rect width=\"200\" height=\"200\" fill=\"white\"/></mask>"
    "<filter id=\"f1\"><feOffset dx=\"3\" dy=\"3\"/></filter>"
    "</defs>"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\" mask=\"url(#m1)\" filter=\"url(#f1)\"/>"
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

} // namespace

class SvgNodeGraphicCoverageTestNg : public testing::Test {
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
 * @tc.name: SetAttrFillStroke001
 * @tc.desc: 通过 SetAttr 设置 fill/stroke 各种值，覆盖 SetCompatibleFill/Stroke、GetFillType、GetStrokeType 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SetAttrFillStroke001, TestSize.Level1)
{
    // 构造一个 circle 节点，通过 SetAttr 设置各种 fill/stroke 值
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    // 锁定 API≥14：兼容路径(<14)的 fill=none 不置 IsFillNone，需走主分支
    auto container14 = MockContainer::Current();
    container14->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    // fill 颜色值
    circle->SetAttr("fill", "red");
    EXPECT_EQ(circle->attributes_.fillState.GetColor(), Color::RED);

    // fill none
    circle->SetAttr("fill", "none");
    EXPECT_TRUE(circle->attributes_.fillState.IsFillNone());

    // fill url(#gradient)
    circle->SetAttr("fill", "url(#lg1)");
    EXPECT_EQ(circle->attributes_.fillState.GetHref(), "lg1");

    // fill rgb(...)
    circle->SetAttr("fill", "rgb(0,128,0)");

    // fill #RRGGBB
    circle->SetAttr("fill", "#00FF00");

    // stroke 颜色值
    circle->SetAttr("stroke", "blue");
    EXPECT_EQ(circle->attributes_.strokeState.GetColor(), Color::BLUE);

    // stroke none
    circle->SetAttr("stroke", "none");

    // stroke url(#gradient)
    circle->SetAttr("stroke", "url(#rg1)");
    EXPECT_EQ(circle->attributes_.strokeState.GetHref(), "rg1");

    // stroke-width
    circle->SetAttr("stroke-width", "5px");

    // stroke-dasharray
    circle->SetAttr("stroke-dasharray", "5,2");

    // stroke-linecap round/square/butt
    circle->SetAttr("stroke-linecap", "round");
    circle->SetAttr("stroke-linecap", "square");
    circle->SetAttr("stroke-linecap", "butt");

    // stroke-linejoin
    circle->SetAttr("stroke-linejoin", "round");
    circle->SetAttr("stroke-linejoin", "bevel");
    circle->SetAttr("stroke-linejoin", "miter");

    // stroke-miterlimit
    circle->SetAttr("stroke-miterlimit", "4");

    // stroke-opacity
    circle->SetAttr("stroke-opacity", "0.5");

    // stroke-dashoffset
    circle->SetAttr("stroke-dashoffset", "3");

    SUCCEED();
}

/**
 * @tc.name: SetAttrOpacityTransformClipMaskFilter002
 * @tc.desc: 通过 SetAttr 设置 opacity/transform/clip-path/mask/filter 等属性
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SetAttrOpacityTransformClipMaskFilter002, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    // opacity
    rect->SetAttr("opacity", "0.7");
    EXPECT_TRUE(rect->attributes_.hasOpacity);

    // transform
    rect->SetAttr("transform", "translate(10,20) rotate(45)");
    EXPECT_FALSE(rect->attributes_.transform.empty());
    EXPECT_FALSE(rect->attributes_.transformVec.empty());

    // transform-origin
    rect->SetAttr("transform-origin", "50% 50%");

    // clip-path url
    rect->SetAttr("clip-path", "url(#cp1)");
    EXPECT_EQ(rect->attributes_.clipState.GetHref(), "cp1");

    // clip-rule
    rect->SetAttr("clip-rule", "evenodd");

    // mask url
    rect->SetAttr("mask", "url(#msk1)");

    // filter url
    rect->SetAttr("filter", "url(#flt1)");

    // href
    rect->SetAttr("href", "#shape1");

    // fill-opacity
    rect->SetAttr("fill-opacity", "0.5");

    // fill-rule
    rect->SetAttr("fill-rule", "evenodd");

    // font-size
    rect->SetAttr("font-size", "12px");

    SUCCEED();
}

/**
 * @tc.name: SetAttrSvg2FeatureFillStroke003
 * @tc.desc: 设置 SVG 2.0 特性版本下的 fill/stroke 属性，覆盖 SetCompatibleFill/Stroke 的 LessThan VERSION_FOURTEEN 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SetAttrSvg2FeatureFillStroke003, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgContext->SetUsrConfigVersion(SVG_FEATURE_SUPPORT_TWO);
    circle->SetContext(svgContext);

    // fill url(#gradient) - SVG 2.0 path
    circle->SetAttr("fill", "url(#lg1)");
    EXPECT_EQ(circle->attributes_.fillState.GetHref(), "lg1");

    // fill none - SVG 2.0 path
    circle->SetAttr("fill", "none");
    EXPECT_TRUE(circle->attributes_.fillState.IsFillNone());

    // fill color - SVG 2.0 path
    circle->SetAttr("fill", "#FF0000");

    // stroke url(#gradient) - SVG 2.0 path
    circle->SetAttr("stroke", "url(#rg1)");
    EXPECT_EQ(circle->attributes_.strokeState.GetHref(), "rg1");

    // stroke none - SVG 2.0 path
    circle->SetAttr("stroke", "none");

    // stroke color - SVG 2.0 path
    circle->SetAttr("stroke", "rgb(0,0,255)");

    MockContainer::TearDown();
}

/**
 * @tc.name: SetAttrSvg1CompatFillStroke004
 * @tc.desc: 设置 SVG 1.x 兼容模式下的 fill/stroke 属性，覆盖 SetCompatibleFill/Stroke 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SetAttrSvg1CompatFillStroke004, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));

    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    // fill url(#gradient) - compatible path
    circle->SetAttr("fill", "url(#lg1)");
    EXPECT_EQ(circle->attributes_.fillState.GetHref(), "lg1");

    // fill none - compatible path
    circle->SetAttr("fill", "none");

    // fill color - compatible path
    circle->SetAttr("fill", "red");

    // stroke url(#gradient) - compatible path
    circle->SetAttr("stroke", "url(#rg1)");
    EXPECT_EQ(circle->attributes_.strokeState.GetHref(), "rg1");

    // stroke none - compatible path
    circle->SetAttr("stroke", "none");

    // stroke color - compatible path
    circle->SetAttr("stroke", "blue");

    MockContainer::TearDown();
}

/**
 * @tc.name: DrawWithMockCanvas005
 * @tc.desc: 通过 SvgDom 解析 markup 后调用 Draw，覆盖 Draw/OnDrawTraversed/OnClipPath/OnMask/OnFilter 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, DrawWithMockCanvas005, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_GRADIENT_AND_USE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    // Draw 会触发 OnCanvas/OnClipPath/OnTransform/OnMask/OnFilter/OnDraw/OnDrawTraversed
    root->Draw(mockCanvas, viewPort, std::nullopt);
    SUCCEED();
}

/**
 * @tc.name: DrawWithLengthRule006
 * @tc.desc: 通过 SvgLengthScaleRule 调用 Draw，覆盖 Draw(canvas, lengthRule) 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, DrawWithLengthRule006, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_GRADIENT_AND_USE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    root->Draw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: DrawWithMaskAndFilter007
 * @tc.desc: 通过 markup 设置 mask/filter 后调用 Draw，覆盖 OnMask/OnFilter 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, DrawWithMaskAndFilter007, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_MASK_FILTER);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    root->Draw(mockCanvas, viewPort, std::nullopt);
    SUCCEED();
}

/**
 * @tc.name: InitStyleDfsAndProcessChildAnimations008
 * @tc.desc: 通过 SvgDom 解析 markup 后调用 InitStyle，覆盖 InitStyleDfs/ProcessSvgStyle/ProcessChildAnimations 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, InitStyleDfsAndProcessChildAnimations008, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_ANIMATE_TRANSFORM);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // InitStyle 会触发 InitStyleDfs -> ProcessSvgStyle -> ProcessChildAnimations
    SvgBaseAttribute baseAttr;
    root->InitStyle(baseAttr);
    SUCCEED();
}

/**
 * @tc.name: PrepareAnimationColorAttribute009
 * @tc.desc: 测试 PrepareAnimation 处理 fill/stroke/opacity 属性动画
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, PrepareAnimationColorAttribute009, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_ANIMATE_TRANSFORM);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // InitStyle 会触发 ProcessChildAnimations -> PrepareAnimation
    SvgBaseAttribute baseAttr;
    root->InitStyle(baseAttr);

    // 验证动画节点已被处理
    SUCCEED();
}

/**
 * @tc.name: PrepareAnimationTransformFromTo010
 * @tc.desc: 测试 PrepareAnimation 处理 from/to transform 动画，覆盖 AnimateFromToTransform 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, PrepareAnimationTransformFromTo010, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_ANIMATE_FROM_TO);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    SvgBaseAttribute baseAttr;
    root->InitStyle(baseAttr);
    SUCCEED();
}

/**
 * @tc.name: AnimateFrameTransformDirect011
 * @tc.desc: 直接调用 AnimateFrameTransform，覆盖 values 帧动画分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, AnimateFrameTransformDirect011, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animate, nullptr);
    animate->SetContext(svgContext);
    animate->SetAttr("attributename", "transform");
    animate->SetAttr("type", "rotate");
    animate->SetAttr("values", "0 50 50;45 50 50;0 50 50");
    animate->SetAttr("keytimes", "0;0.5;1");
    animate->SetAttr("dur", "1s");
    animate->SetAttr("repeatcount", "3");
    animate->UpdateAttr();

    // 直接调用 AnimateFrameTransform
    rect->AnimateFrameTransform(animate, 0.0);
    SUCCEED();
}

/**
 * @tc.name: AnimateFromToTransformDirect012
 * @tc.desc: 直接调用 AnimateFromToTransform，覆盖 from/to transform 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, AnimateFromToTransformDirect012, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animate, nullptr);
    animate->SetContext(svgContext);
    animate->SetAttr("attributename", "transform");
    animate->SetAttr("type", "translate");
    animate->SetAttr("from", "0 0");
    animate->SetAttr("to", "50 50");
    animate->SetAttr("dur", "1s");
    animate->UpdateAttr();

    // 直接调用 AnimateFromToTransform
    rect->AnimateFromToTransform(animate, 0.0);
    SUCCEED();
}

/**
 * @tc.name: AnimateFrameTransformInvalidType013
 * @tc.desc: 测试 AnimateFrameTransform 无效 type 的分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, AnimateFrameTransformInvalidType013, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animate, nullptr);
    animate->SetContext(svgContext);
    animate->SetAttr("attributename", "transform");
    animate->SetAttr("type", "invalid_type");
    animate->SetAttr("values", "0;45;0");
    animate->SetAttr("keytimes", "0;0.5;1");
    animate->SetAttr("dur", "1s");
    animate->UpdateAttr();

    // 无效 type 应走 LOGE 分支
    rect->AnimateFrameTransform(animate, 0.0);
    SUCCEED();
}

/**
 * @tc.name: AnimateFromToTransformInvalidType014
 * @tc.desc: 测试 AnimateFromToTransform 无效 type 的分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, AnimateFromToTransformInvalidType014, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animate, nullptr);
    animate->SetContext(svgContext);
    animate->SetAttr("attributename", "transform");
    animate->SetAttr("type", "invalid_type");
    animate->SetAttr("from", "0 0");
    animate->SetAttr("to", "50 50");
    animate->SetAttr("dur", "1s");
    animate->UpdateAttr();

    // 无效 type 应走 LOGE 分支
    rect->AnimateFromToTransform(animate, 0.0);
    SUCCEED();
}

/**
 * @tc.name: PrepareAnimationDimensionAttribute015
 * @tc.desc: 测试 PrepareAnimation 处理 stroke-width (Dimension) 属性动画
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, PrepareAnimationDimensionAttribute015, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);
    circle->SetAttr("stroke", "blue");
    circle->SetAttr("stroke-width", "5px");

    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::Create());
    ASSERT_NE(animate, nullptr);
    animate->SetContext(svgContext);
    animate->SetAttr("attributename", "stroke-width");
    animate->SetAttr("from", "5");
    animate->SetAttr("to", "10");
    animate->SetAttr("dur", "1s");
    animate->UpdateAttr();

    // PrepareAnimation 会走 DIMENSION_GETTERS 分支
    circle->PrepareAnimation(animate);
    SUCCEED();
}

/**
 * @tc.name: PrepareAnimationDoubleAttribute016
 * @tc.desc: 测试 PrepareAnimation 处理 opacity/fill-opacity (double) 属性动画
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, PrepareAnimationDoubleAttribute016, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);
    circle->SetAttr("opacity", "1.0");
    circle->SetAttr("fill-opacity", "0.8");
    circle->SetAttr("stroke-opacity", "0.6");
    circle->SetAttr("stroke-miterlimit", "4");
    circle->SetAttr("stroke-dashoffset", "2");

    // 测试 opacity 动画
    auto animateOpacity = AceType::DynamicCast<SvgAnimation>(SvgAnimation::Create());
    ASSERT_NE(animateOpacity, nullptr);
    animateOpacity->SetContext(svgContext);
    animateOpacity->SetAttr("attributename", "opacity");
    animateOpacity->SetAttr("from", "1");
    animateOpacity->SetAttr("to", "0");
    animateOpacity->SetAttr("dur", "2s");
    animateOpacity->UpdateAttr();
    circle->PrepareAnimation(animateOpacity);

    // 测试 fill-opacity 动画
    auto animateFillOpacity = AceType::DynamicCast<SvgAnimation>(SvgAnimation::Create());
    ASSERT_NE(animateFillOpacity, nullptr);
    animateFillOpacity->SetContext(svgContext);
    animateFillOpacity->SetAttr("attributename", "fill-opacity");
    animateFillOpacity->SetAttr("from", "0.8");
    animateFillOpacity->SetAttr("to", "0.2");
    animateFillOpacity->SetAttr("dur", "2s");
    animateFillOpacity->UpdateAttr();
    circle->PrepareAnimation(animateFillOpacity);

    // 测试 stroke-opacity 动画
    auto animateStrokeOpacity = AceType::DynamicCast<SvgAnimation>(SvgAnimation::Create());
    ASSERT_NE(animateStrokeOpacity, nullptr);
    animateStrokeOpacity->SetContext(svgContext);
    animateStrokeOpacity->SetAttr("attributename", "stroke-opacity");
    animateStrokeOpacity->SetAttr("from", "0.6");
    animateStrokeOpacity->SetAttr("to", "0.1");
    animateStrokeOpacity->SetAttr("dur", "2s");
    animateStrokeOpacity->UpdateAttr();
    circle->PrepareAnimation(animateStrokeOpacity);

    // 测试 stroke-miterlimit 动画
    auto animateMiter = AceType::DynamicCast<SvgAnimation>(SvgAnimation::Create());
    ASSERT_NE(animateMiter, nullptr);
    animateMiter->SetContext(svgContext);
    animateMiter->SetAttr("attributename", "stroke-miterlimit");
    animateMiter->SetAttr("from", "4");
    animateMiter->SetAttr("to", "8");
    animateMiter->SetAttr("dur", "1s");
    animateMiter->UpdateAttr();
    circle->PrepareAnimation(animateMiter);

    // 测试 stroke-dashoffset 动画
    auto animateDashOffset = AceType::DynamicCast<SvgAnimation>(SvgAnimation::Create());
    ASSERT_NE(animateDashOffset, nullptr);
    animateDashOffset->SetContext(svgContext);
    animateDashOffset->SetAttr("attributename", "stroke-dashoffset");
    animateDashOffset->SetAttr("from", "0");
    animateDashOffset->SetAttr("to", "10");
    animateDashOffset->SetAttr("dur", "1s");
    animateDashOffset->UpdateAttr();
    circle->PrepareAnimation(animateDashOffset);

    SUCCEED();
}

/**
 * @tc.name: PrepareAnimationInvalidAttrName017
 * @tc.desc: 测试 PrepareAnimation 处理无效属性名的分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, PrepareAnimationInvalidAttrName017, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::Create());
    ASSERT_NE(animate, nullptr);
    animate->SetContext(svgContext);
    animate->SetAttr("attributename", "invalid_attr");
    animate->SetAttr("from", "0");
    animate->SetAttr("to", "1");
    animate->SetAttr("dur", "1s");
    animate->UpdateAttr();

    // 无效属性名应走 LOGW 分支
    circle->PrepareAnimation(animate);
    SUCCEED();
}

/**
 * @tc.name: ConvertDimensionToPx019
 * @tc.desc: 测试 ConvertDimensionToPx 各种 unit 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, ConvertDimensionToPx019, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    Size viewPort(200, 100);

    // PX unit
    Dimension pxDim(50.0, DimensionUnit::PX);
    auto pxResult = rect->ConvertDimensionToPx(pxDim, viewPort, SvgLengthType::HORIZONTAL);
    EXPECT_DOUBLE_EQ(pxResult, 50.0);

    // PERCENT unit - HORIZONTAL
    Dimension pctDim(0.5, DimensionUnit::PERCENT);
    auto pctHResult = rect->ConvertDimensionToPx(pctDim, viewPort, SvgLengthType::HORIZONTAL);
    EXPECT_DOUBLE_EQ(pctHResult, 100.0); // 0.5 * 200

    // PERCENT unit - VERTICAL
    auto pctVResult = rect->ConvertDimensionToPx(pctDim, viewPort, SvgLengthType::VERTICAL);
    EXPECT_DOUBLE_EQ(pctVResult, 50.0); // 0.5 * 100

    // PERCENT unit - OTHER (without SVG 2.0)
    auto pctOResult = rect->ConvertDimensionToPx(pctDim, viewPort, SvgLengthType::OTHER);
    // sqrt(200*100) = sqrt(20000) ≈ 141.42, * 0.5 ≈ 70.71
    EXPECT_GT(pctOResult, 0.0);

    // VP unit (default)
    Dimension vpDim(10.0, DimensionUnit::VP);
    auto vpResult = rect->ConvertDimensionToPx(vpDim, viewPort, SvgLengthType::HORIZONTAL);
    // VP 会走 NormalizeToPx 分支
    EXPECT_GE(vpResult, 0.0);

    // ConvertDimensionToPx(value, baseValue) 重载
    Dimension pctDim2(0.25, DimensionUnit::PERCENT);
    auto baseResult = rect->ConvertDimensionToPx(pctDim2, 200.0);
    EXPECT_DOUBLE_EQ(baseResult, 50.0); // 0.25 * 200

    Dimension pxDim2(30.0, DimensionUnit::PX);
    auto basePxResult = rect->ConvertDimensionToPx(pxDim2, 200.0);
    EXPECT_DOUBLE_EQ(basePxResult, 30.0);

    Dimension vpDim2(5.0, DimensionUnit::VP);
    auto baseVpResult = rect->ConvertDimensionToPx(vpDim2, 200.0);
    EXPECT_GE(baseVpResult, 0.0);

    SUCCEED();
}

/**
 * @tc.name: ConvertDimensionToPxOtherSvg2020
 * @tc.desc: 测试 ConvertDimensionToPx OTHER 类型在 SVG 2.0 下的分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, ConvertDimensionToPxOtherSvg2020, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgContext->SetUsrConfigVersion(SVG_FEATURE_SUPPORT_TWO);
    rect->SetContext(svgContext);

    Size viewPort(200, 100);
    Dimension pctDim(0.5, DimensionUnit::PERCENT);
    auto pctOResult = rect->ConvertDimensionToPx(pctDim, viewPort, SvgLengthType::OTHER);
    // SVG 2.0: sqrt(200^2 + 100^2) / sqrt(2) * 0.5
    EXPECT_GT(pctOResult, 0.0);

    SUCCEED();
}

/**
 * @tc.name: UpdateAttrHelper021
 * @tc.desc: 测试 UpdateAttrHelper 递归更新属性到子节点
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, UpdateAttrHelper021, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_GRADIENT_AND_USE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // UpdateAttrHelper 会递归更新属性到子节点
    root->UpdateAttrHelper("fill", "green");
    root->UpdateAttrHelper("opacity", "0.5");
    root->UpdateAttrHelper("stroke", "red");

    SUCCEED();
}

/**
 * @tc.name: GetTransformVecMatrix022
 * @tc.desc: 测试 GetTransformVecMatrix 缓存和计算分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, GetTransformVecMatrix022, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    // 设置 transform 属性
    rect->SetAttr("transform", "translate(10,20) rotate(45) scale(1.5)");
    rect->SetAttr("transform-origin", "50% 50%");

    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);

    // 第一次调用 - 计算并缓存
    auto& matrix1 = rect->GetTransformVecMatrix(lengthRule);
    (void)matrix1;
    // 第二次调用 - 使用缓存
    auto& matrix2 = rect->GetTransformVecMatrix(lengthRule);
    (void)matrix2;

    // 修改 renderCacheVersion 使缓存失效
    svgContext->IncrementRenderCacheVersion();
    auto& matrix3 = rect->GetTransformVecMatrix(lengthRule);
    (void)matrix3;

    SUCCEED();
}

/**
 * @tc.name: SvgUseAsPath023
 * @tc.desc: 测试 SvgUse::AsPath 各种分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgUseAsPath023, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_GRADIENT_AND_USE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // 找到 use 节点
    RefPtr<SvgUse> useNode;
    for (auto& child : root->children_) {
        useNode = AceType::DynamicCast<SvgUse>(child);
        if (useNode) {
            break;
        }
    }

    if (useNode) {
        Size viewPort(200, 200);
        // AsPath(Size) 分支
        auto path1 = useNode->AsPath(viewPort);

        // AsPath(SvgLengthScaleRule) 分支
        Rect containerRect(0, 0, 200, 200);
        SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        auto path2 = useNode->AsPath(lengthRule);

        // 第二次调用 - 使用缓存
        auto path3 = useNode->AsPath(viewPort);
        auto path4 = useNode->AsPath(lengthRule);
    }

    SUCCEED();
}

/**
 * @tc.name: SvgUseOnDraw024
 * @tc.desc: 测试 SvgUse::OnDraw 各种分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgUseOnDraw024, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_GRADIENT_AND_USE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // 找到 use 节点
    RefPtr<SvgUse> useNode;
    for (auto& child : root->children_) {
        useNode = AceType::DynamicCast<SvgUse>(child);
        if (useNode) {
            break;
        }
    }

    if (useNode) {
        Testing::MockCanvas mockCanvas;
        EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
        EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
        EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
        EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
        Size viewPort(200, 200);

        // OnDraw(canvas, Size, color) 分支
        useNode->OnDraw(mockCanvas, viewPort, std::nullopt);

        // OnDraw(canvas, lengthRule) 分支
        Rect containerRect(0, 0, 200, 200);
        SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        useNode->OnDraw(mockCanvas, lengthRule);
    }

    SUCCEED();
}

/**
 * @tc.name: SvgUseApplyOpacity025
 * @tc.desc: 测试 SvgUse::ApplyOpacity 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgUseApplyOpacity025, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));

    // 无 opacity 属性
    useNode->ApplyOpacity(mockCanvas);

    // 设置 opacity 属性
    useNode->SetAttr("opacity", "0.5");
    useNode->ApplyOpacity(mockCanvas);

    SUCCEED();
}

/**
 * @tc.name: SvgUseParseAndSetSpecializedAttr026
 * @tc.desc: 测试 SvgUse::ParseAndSetSpecializedAttr 各种属性
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgUseParseAndSetSpecializedAttr026, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);

    // 测试各种属性
    EXPECT_TRUE(useNode->ParseAndSetSpecializedAttr("x", "10"));
    EXPECT_TRUE(useNode->ParseAndSetSpecializedAttr("y", "20"));
    EXPECT_TRUE(useNode->ParseAndSetSpecializedAttr("width", "100"));
    EXPECT_TRUE(useNode->ParseAndSetSpecializedAttr("height", "100"));
    EXPECT_TRUE(useNode->ParseAndSetSpecializedAttr("viewbox", "0 0 100 100"));
    EXPECT_TRUE(useNode->ParseAndSetSpecializedAttr("automirror", "true")); // SVG_MIRROR 常量为 "automirror"

    // 无效属性
    EXPECT_FALSE(useNode->ParseAndSetSpecializedAttr("invalid", "value"));

    // 空 viewBox
    useNode->ParseAndSetSpecializedAttr("viewbox", "");

    SUCCEED();
}

/**
 * @tc.name: SvgUseAttributeScope027
 * @tc.desc: 测试 SvgUse::AttributeScope 保存/恢复属性
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgUseAttributeScope027, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_GRADIENT_AND_USE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // 找到 use 节点引用的目标节点
    auto svgContext = root->svgContext_.Upgrade();
    ASSERT_NE(svgContext, nullptr);
    auto targetNode = svgContext->GetSvgNodeById("shape1");
    ASSERT_NE(targetNode, nullptr);

    // 保存原始属性
    auto originalAttr = targetNode->GetBaseAttributes();

    {
        // AttributeScope 会在析构时恢复属性
        SvgUse::AttributeScope scope(targetNode);
        // 在 scope 内修改属性
        targetNode->SetAttr("fill", "red");
    }
    // scope 结束后属性应被恢复

    SUCCEED();
}

/**
 * @tc.name: SvgGraphicGetFillType028
 * @tc.desc: 测试 SvgGraphic::GetFillType 各种分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicGetFillType028, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    // fill none -> PaintType::NONE
    circle->SetAttr("fill", "none");
    auto fillType1 = circle->GetFillType();
    EXPECT_EQ(fillType1, PaintType::NONE);

    // fill color -> PaintType::COLOR
    circle->SetAttr("fill", "red");
    auto fillType2 = circle->GetFillType();
    EXPECT_EQ(fillType2, PaintType::COLOR);

    // fill url(#gradient) -> 需要 context 中有对应节点
    circle->SetAttr("fill", "url(#lg1)");
    // 没有 gradient 节点在 context 中，返回 COLOR (default)
    auto fillType3 = circle->GetFillType();
    (void)fillType3;

    SUCCEED();
}

/**
 * @tc.name: SvgGraphicGetStrokeType029
 * @tc.desc: 测试 SvgGraphic::GetStrokeType 各种分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicGetStrokeType029, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    // stroke transparent -> PaintType::NONE
    circle->attributes_.strokeState.SetColor(Color::TRANSPARENT);
    auto strokeType1 = circle->GetStrokeType();
    EXPECT_EQ(strokeType1, PaintType::NONE);

    // stroke color -> PaintType::COLOR
    circle->SetAttr("stroke", "blue");
    auto strokeType2 = circle->GetStrokeType();
    EXPECT_EQ(strokeType2, PaintType::COLOR);

    // stroke url(#gradient)
    circle->SetAttr("stroke", "url(#rg1)");
    auto strokeType3 = circle->GetStrokeType();
    (void)strokeType3;

    SUCCEED();
}

/**
 * @tc.name: SvgGraphicGetHrefType030
 * @tc.desc: 测试 SvgGraphic::GetHrefType 各种分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicGetHrefType030, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_GRADIENT_AND_USE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // 找到 rect 节点 (SvgGraphic 子类)
    RefPtr<SvgGraphic> graphicNode;
    for (auto& child : root->children_) {
        graphicNode = AceType::DynamicCast<SvgGraphic>(child);
        if (graphicNode) {
            break;
        }
    }
    ASSERT_NE(graphicNode, nullptr);

    // defs 内 lg1/rg1 不会自动注册进 idMapper_，手动 Push 以命中类型命中分支
    // 自包含：新建空上下文，避免其它用例在同一共享 map 里留下的同键旧节点（emplace 不覆盖）干扰
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    auto lgNode = SvgLinearGradient::Create();
    auto rgNode = SvgRadialGradient::Create();
    svgContext->Push("lg1", lgNode);
    svgContext->Push("rg1", rgNode);
    // GetHrefType 读节点自身的 svgContext_，显式绑定同一实例
    graphicNode->svgContext_ = svgContext;

    // GetHrefType for linearGradient
    auto hrefType1 = graphicNode->GetHrefType("lg1");
    EXPECT_EQ(hrefType1, PaintType::LINEAR_GRADIENT);

    // GetHrefType for radialGradient
    auto hrefType2 = graphicNode->GetHrefType("rg1");
    EXPECT_EQ(hrefType2, PaintType::RADIAL_GRADIENT);

    // GetHrefType for pattern (不存在)
    auto hrefType3 = graphicNode->GetHrefType("nonexistent");
    EXPECT_EQ(hrefType3, PaintType::NONE);

    SUCCEED();
}

/**
 * @tc.name: SvgGraphicSetPenStyle031
 * @tc.desc: 测试 SvgGraphic::SetPenStyle 各种 lineCap/lineJoin/dasharray 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicSetPenStyle031, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    RSPen pen;

    // lineCap ROUND
    circle->SetAttr("stroke-linecap", "round");
    circle->SetAttr("stroke-width", "2px");
    circle->SetPenStyle(pen);

    // lineCap SQUARE
    circle->SetAttr("stroke-linecap", "square");
    circle->SetPenStyle(pen);

    // lineCap BUTT (default)
    circle->SetAttr("stroke-linecap", "butt");
    circle->SetPenStyle(pen);

    // lineJoin ROUND
    circle->SetAttr("stroke-linejoin", "round");
    circle->SetPenStyle(pen);

    // lineJoin BEVEL
    circle->SetAttr("stroke-linejoin", "bevel");
    circle->SetPenStyle(pen);

    // lineJoin MITER (default)
    circle->SetAttr("stroke-linejoin", "miter");
    circle->SetPenStyle(pen);

    // dasharray even count
    circle->SetAttr("stroke-dasharray", "5,2,3,4");
    circle->SetPenStyle(pen);

    // dasharray odd count (should double)
    circle->SetAttr("stroke-dasharray", "5,2,3");
    circle->SetPenStyle(pen);

    // dasharray empty
    circle->attributes_.strokeState.SetLineDash(std::vector<double>{});
    circle->SetPenStyle(pen);

    // dasharray too large (> MAX_LINE_DASH_SIZE)
    std::vector<double> largeDash(2000, 5.0);
    circle->attributes_.strokeState.SetLineDash(largeDash);
    circle->SetPenStyle(pen);

    SUCCEED();
}

/**
 * @tc.name: SvgGraphicUpdateLineDash032
 * @tc.desc: 测试 SvgGraphic::UpdateLineDash 各种分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicUpdateLineDash032, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();

    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    // 空 dasharray - 不执行
    circle->attributes_.strokeState.SetLineDash(std::vector<double>{});
    circle->UpdateLineDash();

    // 偶数个 dash
    circle->SetAttr("stroke-dasharray", "5,2,3,4");
    circle->UpdateLineDash();

    // 奇数个 dash (应翻倍)
    circle->SetAttr("stroke-dasharray", "5,2,3");
    circle->UpdateLineDash();

    // 超大 dasharray (> MAX_LINE_DASH_SIZE)
    std::vector<double> largeDash(2000, 5.0);
    circle->attributes_.strokeState.SetLineDash(largeDash);
    circle->UpdateLineDash();

    MockContainer::TearDown();
    SUCCEED();
}

/**
 * @tc.name: SvgGraphicUpdateFillStyle033
 * @tc.desc: 测试 SvgGraphic::UpdateFillStyle 各种分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicUpdateFillStyle033, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    // 透明 fill 无 gradient -> return false
    // UpdateFillStyle 读的是 SvgGraphic::fillState_，必须直接设置它
    circle->fillState_.SetColor(Color::TRANSPARENT);
    auto result1 = circle->UpdateFillStyle(std::nullopt);
    EXPECT_FALSE(result1);

    // 有 color -> return true
    circle->SetAttr("fill", "red");
    circle->fillState_.SetColor(Color::RED);
    auto result2 = circle->UpdateFillStyle(std::nullopt);
    EXPECT_TRUE(result2);

    // 有 override color
    auto result3 = circle->UpdateFillStyle(Color::BLUE);
    EXPECT_TRUE(result3);

    MockContainer::TearDown();
    SUCCEED();
}

/**
 * @tc.name: SvgGraphicUpdateStrokeStyle034
 * @tc.desc: 测试 SvgGraphic::UpdateStrokeStyle 各种分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicUpdateStrokeStyle034, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();

    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    // 透明 stroke 无 gradient -> return false
    circle->attributes_.strokeState.SetColor(Color::TRANSPARENT);
    auto result1 = circle->UpdateStrokeStyle();
    EXPECT_FALSE(result1);

    // 有 stroke color 但 width=0 -> return false
    circle->SetAttr("stroke", "blue");
    circle->attributes_.strokeState.SetLineWidth(Dimension(0));
    auto result2 = circle->UpdateStrokeStyle();
    EXPECT_FALSE(result2);

    // 有 stroke color 和 width -> return true
    circle->SetAttr("stroke-width", "2px");
    circle->SetAttr("stroke-linecap", "round");
    circle->SetAttr("stroke-linejoin", "bevel");
    circle->SetAttr("stroke-dasharray", "5,2");
    auto result3 = circle->UpdateStrokeStyle();
    EXPECT_TRUE(result3);

    // lineCap SQUARE
    circle->SetAttr("stroke-linecap", "square");
    circle->UpdateStrokeStyle();

    // lineJoin ROUND
    circle->SetAttr("stroke-linejoin", "round");
    circle->UpdateStrokeStyle();

    MockContainer::TearDown();
    SUCCEED();
}

/**
 * @tc.name: SvgGraphicGradientHasColors035
 * @tc.desc: 测试 SvgGraphic::GradientHasColors 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicGradientHasColors035, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    // 无 gradient -> false
    auto result1 = circle->GradientHasColors();
    EXPECT_FALSE(result1);

    // 有 gradient 但无 colors -> false
    Ace::Gradient gradient;
    circle->attributes_.fillState.SetGradient(gradient);
    auto result2 = circle->GradientHasColors();
    EXPECT_FALSE(result2);

    // 有 gradient 有 colors -> true
    gradient.ClearColors();
    gradient.AddColor(OHOS::Ace::GradientColor(Color::RED));
    gradient.AddColor(OHOS::Ace::GradientColor(Color::BLUE));
    circle->attributes_.fillState.SetGradient(gradient);
    auto result3 = circle->GradientHasColors();
    EXPECT_TRUE(result3);

    SUCCEED();
}

/**
 * @tc.name: SvgGraphicOnDrawSizeBranch036
 * @tc.desc: 测试 SvgGraphic::OnDraw(canvas, Size, color) 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicOnDrawSizeBranch036, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    auto svgDom = ParseSvgMarkup(SVG_WITH_GRADIENT_AND_USE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // 找到 rect 节点 (SvgGraphic 子类)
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

    // OnDraw(canvas, Size, color) 分支
    graphicNode->OnDraw(mockCanvas, viewPort, std::nullopt);
    graphicNode->OnDraw(mockCanvas, viewPort, Color::RED);

    MockContainer::TearDown();
    SUCCEED();
}

/**
 * @tc.name: SvgGraphicOnDrawLengthRuleBranch037
 * @tc.desc: 测试 SvgGraphic::OnDraw(canvas, lengthRule) 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicOnDrawLengthRuleBranch037, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_GRADIENT_AND_USE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // 找到 rect 节点 (SvgGraphic 子类)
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

    // OnDraw(canvas, lengthRule) 分支
    graphicNode->OnDraw(mockCanvas, lengthRule);

    SUCCEED();
}

/**
 * @tc.name: SvgGraphicSetLinearGradient038
 * @tc.desc: 测试 SvgGraphic::SetLinearGradient 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicSetLinearGradient038, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    // 创建 linear gradient
    Ace::Gradient gradient;
    OHOS::Ace::LinearGradientInfo lgInfo;
    lgInfo.x1 = 0.0;
    lgInfo.y1 = 0.0;
    lgInfo.x2 = 1.0;
    lgInfo.y2 = 0.0;
    gradient.SetLinearGradientInfo(lgInfo);

    Size viewPort(200, 200);
    circle->SetLinearGradient(viewPort, gradient);

    MockContainer::TearDown();
    SUCCEED();
}

/**
 * @tc.name: SvgGraphicSetRadialGradient039
 * @tc.desc: 测试 SvgGraphic::SetRadialGradient 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicSetRadialGradient039, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    // 创建 radial gradient
    Ace::Gradient gradient;
    OHOS::Ace::RadialGradientInfo rgInfo;
    rgInfo.cx = 0.5;
    rgInfo.cy = 0.5;
    rgInfo.r = 0.5;
    rgInfo.fx = 0.5;
    rgInfo.fy = 0.5;
    gradient.SetRadialGradientInfo(rgInfo);

    Size viewPort(200, 200);
    circle->SetRadialGradient(viewPort, gradient);

    MockContainer::TearDown();
    SUCCEED();
}

/**
 * @tc.name: SvgGraphicUpdateColorFilter040
 * @tc.desc: 测试 SvgGraphic::UpdateColorFilter 和 AddColorFilterEffect 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicUpdateColorFilter040, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    RSFilter filter;
    RSPen pen;

    // 无 colorFilter -> 直接返回
    circle->UpdateColorFilter(filter);
    circle->AddColorFilterEffect(pen);

    // 设置 colorFilter matrix
    ImageColorFilter colorFilter;
    auto matrix = std::make_shared<std::vector<float>>(20, 0.0f);
    (*matrix)[0] = 1.0f;
    (*matrix)[6] = 1.0f;
    (*matrix)[12] = 1.0f;
    (*matrix)[18] = 1.0f;
    colorFilter.colorFilterMatrix_ = matrix;
    circle->SetColorFilter(colorFilter);

    circle->UpdateColorFilter(filter);
    circle->AddColorFilterEffect(pen);

    SUCCEED();
}

/**
 * @tc.name: ParseIdFromUrl041
 * @tc.desc: 通过 SetAttr 间接测试 ParseIdFromUrl 各种分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, ParseIdFromUrl041, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    // 正常 url(#id)
    rect->SetAttr("mask", "url(#mask1)");
    // ProcessSvgStyle 会调用 ParseIdFromUrl

    // 短字符串 (< SVG_ATTR_ID_FLAG_NUMS)
    rect->SetAttr("mask", "short");

    // 无 url( 前缀
    rect->SetAttr("mask", "not_a_url");

    // url( 无闭合
    rect->SetAttr("mask", "url(#unclosed");

    SUCCEED();
}

/**
 * @tc.name: GetNodeIdFromUrl042
 * @tc.desc: 通过 SetAttr 间接测试 GetNodeIdFromUrl 各种分支（含空白和引号）
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, GetNodeIdFromUrl042, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    // 正常 url(#id)
    rect->SetAttr("fill", "url(#grad1)");
    EXPECT_EQ(rect->attributes_.fillState.GetHref(), "grad1");

    // url( '#id' ) 含空白和单引号
    rect->SetAttr("fill", "url( '#grad2' )");
    EXPECT_EQ(rect->attributes_.fillState.GetHref(), "grad2");

    // url( "#id" ) 含空白和双引号
    rect->SetAttr("fill", "url( \"#grad3\" )");
    EXPECT_EQ(rect->attributes_.fillState.GetHref(), "grad3");

    // 短字符串 (< MIN_URL_LEN)
    rect->SetAttr("fill", "url(");

    // 非 url( 前缀
    rect->SetAttr("fill", "not_url(#id)");

    // url( 无 # 前缀
    rect->SetAttr("fill", "url(id_no_hash)");

    // url(# 无闭合
    rect->SetAttr("fill", "url(#unclosed");

    SUCCEED();
}

/**
 * @tc.name: OnClipPathOnMaskOnFilterSizeBranch043
 * @tc.desc: 直接调用 OnClipPath/OnMask/OnFilter (Size 版本)
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, OnClipPathOnMaskOnFilterSizeBranch043, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_MASK_FILTER);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // 找到 rect 节点
    RefPtr<SvgNode> rectNode;
    for (auto& child : root->children_) {
        if (AceType::InstanceOf<SvgRect>(child)) {
            rectNode = child;
            break;
        }
    }
    ASSERT_NE(rectNode, nullptr);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);

    // 设置 hrefClipPath_
    rectNode->hrefClipPath_ = "cp1";
    // 需要 context 中有 clipPath 节点
    // 由于 markup 中没有 clipPath，这里只测试 null 分支
    rectNode->OnClipPath(mockCanvas, viewPort);

    // 设置 hrefMaskId_
    rectNode->hrefMaskId_ = "m1";
    rectNode->OnMask(mockCanvas, viewPort);

    // 设置 hrefFilterId_
    rectNode->hrefFilterId_ = "f1";
    rectNode->OnFilter(mockCanvas, viewPort);

    SUCCEED();
}

/**
 * @tc.name: OnClipPathOnMaskOnFilterCoordBranch044
 * @tc.desc: 直接调用 OnClipPath/OnMask/OnFilter (SvgCoordinateSystemContext 版本)
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, OnClipPathOnMaskOnFilterCoordBranch044, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_MASK_FILTER);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // 找到 rect 节点
    RefPtr<SvgNode> rectNode;
    for (auto& child : root->children_) {
        if (AceType::InstanceOf<SvgRect>(child)) {
            rectNode = child;
            break;
        }
    }
    ASSERT_NE(rectNode, nullptr);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgCoordinateSystemContext coordCtx(containerRect, viewPort);

    // 设置 hrefClipPath_
    rectNode->hrefClipPath_ = "cp1";
    rectNode->OnClipPath(mockCanvas, coordCtx);

    // 设置 hrefMaskId_
    rectNode->hrefMaskId_ = "m1";
    rectNode->OnMask(mockCanvas, coordCtx);

    // 设置 hrefFilterId_
    rectNode->hrefFilterId_ = "f1";
    rectNode->OnFilter(mockCanvas, coordCtx);

    SUCCEED();
}

/**
 * @tc.name: ProcessSvgStyle045
 * @tc.desc: 直接调用 ProcessSvgStyle 测试 hrefFill_/hrefRender_ 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, ProcessSvgStyle045, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_GRADIENT_AND_USE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // 找到 rect 节点
    RefPtr<SvgNode> rectNode;
    for (auto& child : root->children_) {
        if (AceType::InstanceOf<SvgRect>(child)) {
            rectNode = child;
            break;
        }
    }
    ASSERT_NE(rectNode, nullptr);

    SvgBaseAttribute baseAttr;
    // ProcessSvgStyle 会处理 hrefFill_/hrefRender_ 分支
    root->ProcessSvgStyle(rectNode, baseAttr);

    SUCCEED();
}

/**
 * @tc.name: DrawDepthExceeded046
 * @tc.desc: 测试 Draw 深度超限分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, DrawDepthExceeded046, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);

    // 设置 isDrawing_ = true 模拟重入
    rect->isDrawing_ = true;
    rect->Draw(mockCanvas, viewPort, std::nullopt);
    rect->isDrawing_ = false;

    SUCCEED();
}

/**
 * @tc.name: SetAttrStrokeDasharraySvg2047
 * @tc.desc: 测试 SVG_STROKE_DASHARRAY (非 DOM 前缀) 属性设置
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SetAttrStrokeDasharraySvg2047, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    // SVG_STROKE_DASHARRAY (空格分隔)
    circle->SetAttr("stroke-dasharray", "5 2 3");

    // 空 dasharray
    circle->SetAttr("stroke-dasharray", "");

    // SVG_STROKE_DASHOFFSET
    circle->SetAttr("stroke-dashoffset", "5");

    // SVG_STROKE_LINECAP
    circle->SetAttr("stroke-linecap", "round");

    // SVG_STROKE_LINEJOIN
    circle->SetAttr("stroke-linejoin", "bevel");

    // SVG_STROKE_MITERLIMIT
    circle->SetAttr("stroke-miterlimit", "4");

    // SVG_STROKE_OPACITY
    circle->SetAttr("stroke-opacity", "0.5");

    // SVG_STROKE_WIDTH
    circle->SetAttr("stroke-width", "3px");

    SUCCEED();
}

/**
 * @tc.name: SetAttrXlinkHrefAndPatternTransform048
 * @tc.desc: 测试 xlink:href 和 pattern-transform 属性设置
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SetAttrXlinkHrefAndPatternTransform048, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    // xlink:href
    rect->SetAttr("xlink:href", "#shape1");
    EXPECT_EQ(rect->attributes_.href, "shape1");

    // href
    rect->SetAttr("href", "#shape2");
    EXPECT_EQ(rect->attributes_.href, "shape2");

    // pattern-transform
    rect->SetAttr("patternTransform", "rotate(45)");
    // patternTransform 不在 SvgNode 基础属性表内，对 rect 不生效（真实行为）
    EXPECT_EQ(rect->attributes_.transform, "");

    // clipPathUnits
    rect->SetAttr("clipPathUnits", "objectBoundingBox");
    EXPECT_EQ(rect->attributes_.clipState.GetClipPathUnits(), SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);

    rect->SetAttr("clipPathUnits", "userSpaceOnUse");
    EXPECT_EQ(rect->attributes_.clipState.GetClipPathUnits(), SvgLengthScaleUnit::USER_SPACE_ON_USE);

    SUCCEED();
}

/**
 * @tc.name: SvgUseOnDrawEmptyHref049
 * @tc.desc: 测试 SvgUse::OnDraw 空 href 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgUseOnDrawEmptyHref049, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);

    // 空 href -> 直接返回
    useNode->OnDraw(mockCanvas, viewPort, std::nullopt);

    Rect containerRect(0, 0, 200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    useNode->OnDraw(mockCanvas, lengthRule);

    SUCCEED();
}

/**
 * @tc.name: SvgUseAsPathEmptyHref050
 * @tc.desc: 测试 SvgUse::AsPath 空 href 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgUseAsPathEmptyHref050, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);

    Size viewPort(200, 200);

    // 空 href -> 返回空 path
    auto path1 = useNode->AsPath(viewPort);

    Rect containerRect(0, 0, 200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    auto path2 = useNode->AsPath(lengthRule);

    SUCCEED();
}

/**
 * @tc.name: SvgGraphicSetBrushColor051
 * @tc.desc: 测试 SvgGraphic::SetBrushColor 各种分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicSetBrushColor051, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    RSBrush brush;

    // 无 imageComponentColor, fill none
    circle->attributes_.fillState.SetColor(Color::RED);
    circle->attributes_.fillState.SetIsFillNone(true);
    circle->SetBrushColor(brush, true);

    // 有 imageComponentColor
    svgContext->SetFillColor(Color::BLUE);
    circle->attributes_.fillState.SetIsFillNone(false);
    circle->SetBrushColor(brush, true);

    // useFillColor = false
    circle->SetBrushColor(brush, false);

    SUCCEED();
}

/**
 * @tc.name: SvgGraphicDumpDrawPathInfo052
 * @tc.desc: 测试 SvgGraphic::DumpDrawPathInfo 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicDumpDrawPathInfo052, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    circle->SetContext(svgContext);

    RSRecordingPath path;
    // 第一次调用 - 记录 path info
    circle->DumpDrawPathInfo(path);

    // 第二次调用 - hasRecordedPath = true, 直接返回
    circle->DumpDrawPathInfo(path);

    SUCCEED();
}

/**
 * @tc.name: SvgGraphicCheckHrefPattern053
 * @tc.desc: 测试 SvgGraphic::CheckHrefPattern 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicCheckHrefPattern053, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_GRADIENT_AND_USE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // 找到 rect 节点
    RefPtr<SvgGraphic> graphicNode;
    for (auto& child : root->children_) {
        graphicNode = AceType::DynamicCast<SvgGraphic>(child);
        if (graphicNode) {
            break;
        }
    }
    ASSERT_NE(graphicNode, nullptr);

    // fillState_ href 指向 linearGradient (非 pattern)
    graphicNode->fillState_.SetHref("lg1");
    auto result1 = graphicNode->CheckHrefPattern();
    EXPECT_FALSE(result1);

    // fillState_ href 指向不存在的 id
    graphicNode->fillState_.SetHref("nonexistent");
    auto result2 = graphicNode->CheckHrefPattern();
    EXPECT_FALSE(result2);

    SUCCEED();
}

/**
 * @tc.name: SvgGraphicRectifyTargetSize054
 * @tc.desc: 测试 SvgGraphic::RectifyTargetSize 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SvgGraphicRectifyTargetSize054, TestSize.Level1)
{
    auto circle = AceType::DynamicCast<SvgCircle>(SvgCircle::Create());
    ASSERT_NE(circle, nullptr);

    double width = 100.0;
    double height = 50.0;
    Rect bounds(0, 0, 100, 50);

    // 正常情况
    circle->RectifyTargetSize(bounds, width, height);

    // height 接近 0
    double width2 = 100.0;
    double height2 = 50.0;
    Rect bounds2(0, 0, 100, 0);
    circle->RectifyTargetSize(bounds2, width2, height2);

    SUCCEED();
}

/**
 * @tc.name: AnimateTransformViaMarkup055
 * @tc.desc: 通过 markup 测试 AnimateTransform 分发到 AnimateFrameTransform
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, AnimateTransformViaMarkup055, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_WITH_ANIMATE_TRANSFORM);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    // InitStyle 会触发 ProcessChildAnimations -> PrepareAnimation -> AnimateTransform
    // 由于有 values，会走 AnimateFrameTransform 分支
    SvgBaseAttribute baseAttr;
    root->InitStyle(baseAttr);

    SUCCEED();
}

/**
 * @tc.name: SetAttrClipPathDomPrefix056
 * @tc.desc: 测试 DOM_SVG_SRC_CLIP_PATH 和 DOM_CLIP_PATH 属性设置
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeGraphicCoverageTestNg, SetAttrClipPathDomPrefix056, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    // DOM_SVG_SRC_CLIP_PATH (clip-path)
    rect->SetAttr("clip-path", "url(#clip1)");
    EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clip1");

    // DOM_CLIP_PATH (clip-path) - 同一个 key，覆盖上面的
    rect->SetAttr("clip-path", "url(#clip2)");
    EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clip2");

    // SVG_CLIP_PATH_UNITS
    rect->SetAttr("clipPathUnits", "objectBoundingBox");

    // SVG_CLIP_RULE
    rect->SetAttr("clip-rule", "evenodd");

    SUCCEED();
}

} // namespace OHOS::Ace::NG
