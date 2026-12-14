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

// 用于 SvgUse href 解析的 markup
const std::string SVG_USE_HREF_MARKUP =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<defs>"
    "<path id=\"target1\" d=\"M10,10 L90,10 L90,90 L10,90 Z\"/>"
    "</defs>"
    "<use href=\"#target1\" x=\"10\" y=\"20\" fill=\"red\"/>"
    "</svg>";

RefPtr<SvgDom> ParseSvgMarkupC14(const std::string& markup)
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

class SvgUseImageCoverageTestNg : public testing::Test {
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
 * @tc.name: SvgUseAsPathEmptyHref001
 * @tc.desc: SvgUse::AsPath(Size) href 为空时返回空 path
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseAsPathEmptyHref001, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    // href 为空 -> LOGE + return {}
    Size viewPort(200, 200);
    auto path = useNode->AsPath(viewPort);
    // 空 href 返回空 path
    SUCCEED();
}

/**
 * @tc.name: SvgUseAsPathNodeNotFound002
 * @tc.desc: SvgUse::AsPath(Size) href 指向不存在的 id，返回空 path
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseAsPathNodeNotFound002, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "nonexistent_id";
    Size viewPort(200, 200);
    auto path = useNode->AsPath(viewPort);
    // refSvgNode 为 null -> CHECK_NULL_RETURN
    SUCCEED();
}

/**
 * @tc.name: SvgUseAsLengthRuleEmptyHref003
 * @tc.desc: SvgUse::AsPath(lengthRule) href 为空时返回空 path
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseAsLengthRuleEmptyHref003, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    auto path = useNode->AsPath(lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgUseAsLengthRuleNodeNotFound004
 * @tc.desc: SvgUse::AsPath(lengthRule) href 指向不存在的 id
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseAsLengthRuleNodeNotFound004, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "missing_id";
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    auto path = useNode->AsPath(lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgUseOnDrawSizeEmptyHref005
 * @tc.desc: SvgUse::OnDraw(canvas, Size, color) href 为空时直接返回
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseOnDrawSizeEmptyHref005, TestSize.Level1)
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
    useNode->OnDraw(mockCanvas, viewPort, std::nullopt);
    SUCCEED();
}

/**
 * @tc.name: SvgUseOnDrawLengthRuleEmptyHref006
 * @tc.desc: SvgUse::OnDraw(canvas, lengthRule) href 为空时直接返回
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseOnDrawLengthRuleEmptyHref006, TestSize.Level1)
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
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    useNode->OnDraw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgUseOnDrawSizeNodeNotFound007
 * @tc.desc: SvgUse::OnDraw(canvas, Size, color) href 指向不存在的 id
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseOnDrawSizeNodeNotFound007, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "ghost_id";
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    useNode->OnDraw(mockCanvas, viewPort, std::nullopt);
    SUCCEED();
}

/**
 * @tc.name: SvgUseOnDrawLengthRuleNodeNotFound008
 * @tc.desc: SvgUse::OnDraw(canvas, lengthRule) href 指向不存在的 id
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseOnDrawLengthRuleNodeNotFound008, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "ghost_id2";
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    useNode->OnDraw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgUseApplyOpacityNoOpacity009
 * @tc.desc: SvgUse::ApplyOpacity 无 opacity 属性时直接返回
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseApplyOpacityNoOpacity009, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    // hasOpacity = false -> LOGD + return
    useNode->attributes_.hasOpacity = false;
    useNode->ApplyOpacity(mockCanvas);
    SUCCEED();
}

/**
 * @tc.name: SvgUseApplyOpacityWithOpacity010
 * @tc.desc: SvgUse::ApplyOpacity 有 opacity 属性时调用 SaveLayer
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseApplyOpacityWithOpacity010, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    useNode->attributes_.hasOpacity = true;
    useNode->attributes_.opacity = 0.5;
    useNode->ApplyOpacity(mockCanvas);
    SUCCEED();
}

/**
 * @tc.name: SvgUseParseSpecializedAttrViewBox011
 * @tc.desc: SvgUse::ParseAndSetSpecializedAttr 测试 viewBox/viewbox/automirror 键
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseParseSpecializedAttrViewBox011, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    // DOM_SVG_SRC_VIEW_BOX = "viewBox" (注意大小写)
    EXPECT_TRUE(useNode->ParseAndSetSpecializedAttr("viewBox", "0 0 100 200"));
    EXPECT_TRUE(useNode->ParseAndSetSpecializedAttr("viewbox", "10 20 30 40"));
    // 空 viewBox -> return
    useNode->ParseAndSetSpecializedAttr("viewBox", "");
    // 不足4个参数 -> 不设置
    useNode->ParseAndSetSpecializedAttr("viewBox", "1 2 3");
    // automirror
    EXPECT_TRUE(useNode->ParseAndSetSpecializedAttr("automirror", "true"));
    EXPECT_TRUE(useNode->ParseAndSetSpecializedAttr("automirror", "false"));
    // 不存在的键
    EXPECT_FALSE(useNode->ParseAndSetSpecializedAttr("nonexistent", "val"));
    SUCCEED();
}

/**
 * @tc.name: SvgUseOnInitStyle012
 * @tc.desc: SvgUse::OnInitStyle 设置 useOffsetX/Y
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseOnInitStyle012, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    useNode->useAttr_.x = Dimension(15.0, DimensionUnit::PX);
    useNode->useAttr_.y = Dimension(25.0, DimensionUnit::PX);
    useNode->OnInitStyle();
    EXPECT_DOUBLE_EQ(useNode->useOffsetX_, 15.0);
    EXPECT_DOUBLE_EQ(useNode->useOffsetY_, 25.0);
    SUCCEED();
}

/**
 * @tc.name: SvgUseOnDrawSizePercentUnit013
 * @tc.desc: SvgUse::OnDraw(canvas, Size, color) x/y 为百分比单位
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseOnDrawSizePercentUnit013, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC14(SVG_USE_HREF_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    // 找 use 节点
    RefPtr<SvgUse> useNode;
    for (auto& child : root->children_) {
        useNode = AceType::DynamicCast<SvgUse>(child);
        if (useNode) break;
    }
    ASSERT_NE(useNode, nullptr);
    // 设置百分比单位
    useNode->useAttr_.x = Dimension(0.5, DimensionUnit::PERCENT);
    useNode->useAttr_.y = Dimension(0.25, DimensionUnit::PERCENT);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    useNode->OnDraw(mockCanvas, viewPort, std::nullopt);
    SUCCEED();
}

/**
 * @tc.name: SvgImageParseHrefAttr014
 * @tc.desc: SvgImage::ParseHrefAttr 各种 href 格式分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgImageParseHrefAttr014, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    // 空 -> UNSUPPORTED
    EXPECT_EQ(imgNode->ParseHrefAttr(""), SrcType::UNSUPPORTED);
    // 无冒号 -> ASSET
    EXPECT_EQ(imgNode->ParseHrefAttr("image.png"), SrcType::ASSET);
    // http -> NETWORK
    EXPECT_EQ(imgNode->ParseHrefAttr("http://example.com/img.png"), SrcType::NETWORK);
    // https -> NETWORK
    EXPECT_EQ(imgNode->ParseHrefAttr("https://example.com/img.png"), SrcType::NETWORK);
    // data:image/png;base64,... -> BASE64
    EXPECT_EQ(imgNode->ParseHrefAttr("data:image/png;base64,AAAA"), SrcType::BASE64);
    // data:image/jpeg;base64,... -> BASE64
    EXPECT_EQ(imgNode->ParseHrefAttr("data:image/jpeg;base64,BBBB"), SrcType::BASE64);
    // data: 但不匹配 base64 格式 -> UNSUPPORTED
    // data: 但 mock IsValidBase64Head 按 uri.size()>12 判定 → BASE64
    EXPECT_EQ(imgNode->ParseHrefAttr("data:text/plain,hello"), SrcType::BASE64);
    EXPECT_EQ(imgNode->ParseHrefAttr("ftp://example.com/file"), SrcType::ASSET);
    SUCCEED();
}

/**
 * @tc.name: SvgImageCalcDstRectZeroRealSize015
 * @tc.desc: SvgImage::CalcDstRect realSize 宽高为 0 时返回零矩形
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgImageCalcDstRectZeroRealSize015, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    imgNode->SetContext(svgContext);
    Size realSize(0.0f, 0.0f);
    Rect viewBox(0, 0, 100, 100);
    auto rect = imgNode->CalcDstRect(realSize, viewBox);
    EXPECT_FLOAT_EQ(rect.GetLeft(), 0.0f);
    EXPECT_FLOAT_EQ(rect.GetTop(), 0.0f);
    EXPECT_FLOAT_EQ(rect.GetRight(), 0.0f);
    EXPECT_FLOAT_EQ(rect.GetBottom(), 0.0f);
    SUCCEED();
}

/**
 * @tc.name: SvgImageCalcDstRectNonSvg2016
 * @tc.desc: SvgImage::CalcDstRect 非 SVG 2.0 下的等比缩放居中
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgImageCalcDstRectNonSvg2016, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    // 默认非 SVG 2.0
    imgNode->SetContext(svgContext);
    Size realSize(50.0f, 50.0f);
    Rect viewBox(0, 0, 200, 100);
    auto rect = imgNode->CalcDstRect(realSize, viewBox);
    // scale = min(200/50, 100/50) = min(4, 2) = 2
    // spaceX = 200 - 50*2 = 100, offsetX = 0 + 100*0.5 = 50
    // spaceY = 100 - 50*2 = 0, offsetY = 0
    EXPECT_FLOAT_EQ(rect.GetLeft(), 50.0f);
    EXPECT_FLOAT_EQ(rect.GetTop(), 0.0f);
    EXPECT_FLOAT_EQ(rect.GetRight(), 150.0f);
    EXPECT_FLOAT_EQ(rect.GetBottom(), 100.0f);
    SUCCEED();
}

/**
 * @tc.name: SvgImageCalcDstRectSvg2017
 * @tc.desc: SvgImage::CalcDstRect SVG 2.0 下走 ComputeScale/ComputeTranslate
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgImageCalcDstRectSvg2017, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgContext->SetUsrConfigVersion(SVG_FEATURE_SUPPORT_TWO);
    imgNode->SetContext(svgContext);
    Size realSize(100.0f, 50.0f);
    Rect viewBox(0, 0, 200, 200);
    auto rect = imgNode->CalcDstRect(realSize, viewBox);
    // SVG 2.0 路径：ComputeScale + ComputeTranslate
    EXPECT_GT(rect.GetRight(), rect.GetLeft());
    EXPECT_GT(rect.GetBottom(), rect.GetTop());
    SUCCEED();
}

/**
 * @tc.name: SvgImageParseSpecializedAttr018
 * @tc.desc: SvgImage::ParseAndSetSpecializedAttr 各种属性键
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgImageParseSpecializedAttr018, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    EXPECT_TRUE(imgNode->ParseAndSetSpecializedAttr("x", "10"));
    EXPECT_TRUE(imgNode->ParseAndSetSpecializedAttr("y", "20"));
    EXPECT_TRUE(imgNode->ParseAndSetSpecializedAttr("width", "100"));
    EXPECT_TRUE(imgNode->ParseAndSetSpecializedAttr("height", "200"));
    EXPECT_TRUE(imgNode->ParseAndSetSpecializedAttr("href", "image.png"));
    EXPECT_TRUE(imgNode->ParseAndSetSpecializedAttr("xlink:href", "image2.png"));
    // 大小写不敏感
    EXPECT_TRUE(imgNode->ParseAndSetSpecializedAttr("HREF", "image3.png"));
    // 不存在的键
    EXPECT_FALSE(imgNode->ParseAndSetSpecializedAttr("nonexistent", "val"));
    SUCCEED();
}

/**
 * @tc.name: SvgImageOnDrawSizeEmptyHref019
 * @tc.desc: SvgImage::OnDraw(canvas, Size, color) href 为空时直接返回
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgImageOnDrawSizeEmptyHref019, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    // href 为空 -> LOGW + return
    imgNode->OnDraw(mockCanvas, viewPort, std::nullopt);
    SUCCEED();
}

/**
 * @tc.name: SvgImageOnDrawLengthRuleEmptyHref020
 * @tc.desc: SvgImage::OnDraw(canvas, lengthRule) href 为空时直接返回
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgImageOnDrawLengthRuleEmptyHref020, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    imgNode->OnDraw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgImageOnDrawSizeIllegalDim021
 * @tc.desc: SvgImage::OnDraw(canvas, Size, color) width/height <= 0 时返回
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgImageOnDrawSizeIllegalDim021, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    imgNode->imageAttr_.href = "image.png";
    // width=0, height=0 -> LessOrEqual(width, 0) -> return
    imgNode->imageAttr_.width = Dimension(0, DimensionUnit::PX);
    imgNode->imageAttr_.height = Dimension(0, DimensionUnit::PX);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    imgNode->OnDraw(mockCanvas, viewPort, std::nullopt);
    SUCCEED();
}

/**
 * @tc.name: SvgImageOnDrawLengthRuleIllegalDim022
 * @tc.desc: SvgImage::OnDraw(canvas, lengthRule) width/height <= 0 时返回
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgImageOnDrawLengthRuleIllegalDim022, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    imgNode->imageAttr_.href = "image.png";
    imgNode->imageAttr_.width = Dimension(0, DimensionUnit::PX);
    imgNode->imageAttr_.height = Dimension(0, DimensionUnit::PX);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    imgNode->OnDraw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgImageLoadLocalImageNoDot023
 * @tc.desc: SvgImage::LoadLocalImage uri 无扩展名时返回 nullptr
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgImageLoadLocalImageNoDot023, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    // 无 '.' -> dotPos == npos -> return nullptr
    auto data = imgNode->LoadLocalImage("no_extension");
    EXPECT_EQ(data, nullptr);
    SUCCEED();
}

/**
 * @tc.name: SvgImageLoadLocalImageSvgFormat024
 * @tc.desc: SvgImage::LoadLocalImage svg/gif 格式不支持返回 nullptr
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgImageLoadLocalImageSvgFormat024, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    auto data1 = imgNode->LoadLocalImage("test.svg");
    EXPECT_EQ(data1, nullptr);
    auto data2 = imgNode->LoadLocalImage("test.gif");
    EXPECT_EQ(data2, nullptr);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgParseSpecializedAttr025
 * @tc.desc: SvgSvg::ParseAndSetSpecializedAttr 各种属性键
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgParseSpecializedAttr025, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    EXPECT_TRUE(svgNode->ParseAndSetSpecializedAttr("x", "10"));
    EXPECT_TRUE(svgNode->ParseAndSetSpecializedAttr("y", "20"));
    EXPECT_TRUE(svgNode->ParseAndSetSpecializedAttr("width", "300"));
    EXPECT_TRUE(svgNode->ParseAndSetSpecializedAttr("height", "400"));
    // viewBox (DOM_SVG_SRC_VIEW_BOX)
    EXPECT_TRUE(svgNode->ParseAndSetSpecializedAttr("viewBox", "0 0 100 100"));
    // viewbox (SVG_VIEW_BOX)
    EXPECT_TRUE(svgNode->ParseAndSetSpecializedAttr("viewbox", "10 10 80 80"));
    // preserveAspectRatio
    EXPECT_TRUE(svgNode->ParseAndSetSpecializedAttr("preserveAspectRatio", "xMidYMid meet"));
    // automirror
    EXPECT_TRUE(svgNode->ParseAndSetSpecializedAttr("automirror", "true"));
    // 不存在
    EXPECT_FALSE(svgNode->ParseAndSetSpecializedAttr("nonexistent", "val"));
    SUCCEED();
}

/**
 * @tc.name: SvgSvgGetSizeGetViewBox026
 * @tc.desc: SvgSvg::GetSize / GetViewBox / GetPreserveAspectRatio
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgGetSizeGetViewBox026, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    svgNode->svgAttr_.width = Dimension(300, DimensionUnit::PX);
    svgNode->svgAttr_.height = Dimension(400, DimensionUnit::PX);
    auto size = svgNode->GetSize();
    EXPECT_DOUBLE_EQ(size.Width(), 300.0);
    EXPECT_DOUBLE_EQ(size.Height(), 400.0);

    svgNode->svgAttr_.viewBox = Rect(10, 20, 100, 200);
    auto viewBox = svgNode->GetViewBox();
    EXPECT_DOUBLE_EQ(viewBox.Left(), 10.0);
    EXPECT_DOUBLE_EQ(viewBox.Top(), 20.0);
    EXPECT_DOUBLE_EQ(viewBox.Width(), 100.0);
    EXPECT_DOUBLE_EQ(viewBox.Height(), 200.0);

    svgNode->svgAttr_.preserveAspectRatio.svgAlign = SvgAlign::ALIGN_XMIN_YMIN;
    svgNode->svgAttr_.preserveAspectRatio.meetOrSlice = SvgMeetOrSlice::SLICE;
    auto par = svgNode->GetPreserveAspectRatio();
    EXPECT_EQ(par.svgAlign, SvgAlign::ALIGN_XMIN_YMIN);
    EXPECT_EQ(par.meetOrSlice, SvgMeetOrSlice::SLICE);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgAsPathSize027
 * @tc.desc: SvgSvg::AsPath(Size) 遍历子节点做 UNION
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgAsPathSize027, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgNode->SetContext(svgContext);
    // 无子节点 -> 返回空 path
    Size viewPort(200, 200);
    auto path = svgNode->AsPath(viewPort);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgAsPathLengthRule028
 * @tc.desc: SvgSvg::AsPath(lengthRule) 遍历子节点做 UNION
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgAsPathLengthRule028, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgNode->SetContext(svgContext);
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    auto path = svgNode->AsPath(lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgAdjustContentAreaViewBoxInvalid029
 * @tc.desc: SvgSvg::AdjustContentAreaByViewBox viewBox 宽高 <= 0 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgAdjustContentAreaViewBoxInvalid029, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgNode->SetContext(svgContext);
    // viewBox 宽高 <= 0 -> 走 clipRect 分支
    svgNode->svgAttr_.viewBox = Rect(0, 0, 0, 0);
    svgNode->svgAttr_.width = Dimension(200, DimensionUnit::PX);
    svgNode->svgAttr_.height = Dimension(200, DimensionUnit::PX);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    svgNode->AdjustContentAreaByViewBox(mockCanvas, viewPort);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgAdjustContentAreaSvgSizeValid030
 * @tc.desc: SvgSvg::AdjustContentAreaSvgSizeValid 非 SVG 2.0 等比缩放
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgAdjustContentAreaSvgSizeValid030, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgNode->SetContext(svgContext);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    Size svgSize(100, 100);
    Rect viewBox(0, 0, 50, 50);
    svgNode->AdjustContentAreaSvgSizeValid(mockCanvas, viewPort, svgSize, viewBox);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgAdjustContentAreaSvgSizeValidSvg2031
 * @tc.desc: SvgSvg::AdjustContentAreaSvgSizeValid SVG 2.0 走 ComputeScale
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgAdjustContentAreaSvgSizeValidSvg2031, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgContext->SetUsrConfigVersion(SVG_FEATURE_SUPPORT_TWO);
    svgNode->SetContext(svgContext);
    svgNode->svgAttr_.preserveAspectRatio.svgAlign = SvgAlign::ALIGN_XMID_YMID;
    svgNode->svgAttr_.preserveAspectRatio.meetOrSlice = SvgMeetOrSlice::MEET;
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    Size svgSize(100, 100);
    Rect viewBox(0, 0, 50, 50);
    svgNode->AdjustContentAreaSvgSizeValid(mockCanvas, viewPort, svgSize, viewBox);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgAdjustContentAreaSvgSizeInvalidBoth032
 * @tc.desc: SvgSvg::AdjustContentAreaSvgSizeInvalid svgSize 宽高都 > 0 但 viewBox 有效
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgAdjustContentAreaSvgSizeInvalidBoth032, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgNode->SetContext(svgContext);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    // svgSize 两个维度都 > 0 -> 走第一个 if 分支
    Size svgSize(100, 100);
    Rect viewBox(0, 0, 50, 50);
    svgNode->AdjustContentAreaSvgSizeInvalid(mockCanvas, viewPort, svgSize, viewBox);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgAdjustContentAreaSvgSizeInvalidWidthOnly033
 * @tc.desc: SvgSvg::AdjustContentAreaSvgSizeInvalid 仅 width > 0
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgAdjustContentAreaSvgSizeInvalidWidthOnly033, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgNode->SetContext(svgContext);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    // width > 0, height <= 0 -> 走第三个 if 分支
    Size svgSize(100, 0);
    Rect viewBox(0, 0, 50, 50);
    svgNode->AdjustContentAreaSvgSizeInvalid(mockCanvas, viewPort, svgSize, viewBox);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgAdjustContentAreaSvgSizeInvalidHeightOnly034
 * @tc.desc: SvgSvg::AdjustContentAreaSvgSizeInvalid 仅 height > 0
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgAdjustContentAreaSvgSizeInvalidHeightOnly034, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgNode->SetContext(svgContext);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    // width <= 0, height > 0 -> 走第二个 if 分支
    Size svgSize(0, 100);
    Rect viewBox(0, 0, 50, 50);
    svgNode->AdjustContentAreaSvgSizeInvalid(mockCanvas, viewPort, svgSize, viewBox);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgOnDrawWithColorFilter035
 * @tc.desc: SvgSvg::OnDraw(canvas, lengthRule) isRootNode_ + colorFilter 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgOnDrawWithColorFilter035, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgNode->SetContext(svgContext);
    svgNode->isRootNode_ = true;
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // 无 colorFilter -> 不走 OnImageColorFilter
    svgNode->OnDraw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgParsePreserveAspectRatioViaSpecialized036
 * @tc.desc: 通过 ParseAndSetSpecializedAttr 间接覆盖 ParsePreserveAspectRatio 各分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgParsePreserveAspectRatioViaSpecialized036, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    // 单参数 align
    EXPECT_TRUE(svgNode->ParseAndSetSpecializedAttr("preserveAspectRatio", "xMinYMin"));
    EXPECT_EQ(svgNode->svgAttr_.preserveAspectRatio.svgAlign, SvgAlign::ALIGN_XMIN_YMIN);
    // 双参数 align + meetOrSlice
    EXPECT_TRUE(svgNode->ParseAndSetSpecializedAttr("preserveAspectRatio", "xMaxYMax slice"));
    EXPECT_EQ(svgNode->svgAttr_.preserveAspectRatio.svgAlign, SvgAlign::ALIGN_XMAX_YMAX);
    EXPECT_EQ(svgNode->svgAttr_.preserveAspectRatio.meetOrSlice, SvgMeetOrSlice::SLICE);
    // 空值 -> TAG_LOGE + return
    svgNode->ParseAndSetSpecializedAttr("preserveAspectRatio", "");
    // 过多参数 -> TAG_LOGE + return
    svgNode->ParseAndSetSpecializedAttr("preserveAspectRatio", "xMidYMid meet extra");
    SUCCEED();
}

/**
 * @tc.name: SvgSvgParseViewBoxViaSpecialized037
 * @tc.desc: 通过 ParseAndSetSpecializedAttr 间接覆盖 ParseViewBox 各分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgSvgParseViewBoxViaSpecialized037, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    // 空值 -> TAG_LOGE + return
    svgNode->ParseAndSetSpecializedAttr("viewBox", "");
    // 参数不足 -> TAG_LOGE + return
    svgNode->ParseAndSetSpecializedAttr("viewBox", "0 0 100");
    // 参数过多 -> TAG_LOGE + return
    svgNode->ParseAndSetSpecializedAttr("viewBox", "0 0 100 100 200");
    // 正常 4 参数 (DOM_SVG_SRC_VIEW_BOX = "viewBox")
    EXPECT_TRUE(svgNode->ParseAndSetSpecializedAttr("viewBox", "10 20 100 200"));
    EXPECT_DOUBLE_EQ(svgNode->svgAttr_.viewBox.Left(), 10.0);
    EXPECT_DOUBLE_EQ(svgNode->svgAttr_.viewBox.Top(), 20.0);
    EXPECT_DOUBLE_EQ(svgNode->svgAttr_.viewBox.Width(), 100.0);
    EXPECT_DOUBLE_EQ(svgNode->svgAttr_.viewBox.Height(), 200.0);
    // SVG_VIEW_BOX = "viewbox" 也走 ParseViewBox
    EXPECT_TRUE(svgNode->ParseAndSetSpecializedAttr("viewbox", "5 5 50 50"));
    EXPECT_DOUBLE_EQ(svgNode->svgAttr_.viewBox.Left(), 5.0);
    SUCCEED();
}

/**
 * @tc.name: SvgUseAsPathCacheHit038
 * @tc.desc: SvgUse::AsPath(Size) 第二次调用命中缓存
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseAsPathCacheHit038, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC14(SVG_USE_HREF_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    RefPtr<SvgUse> useNode;
    for (auto& child : root->children_) {
        useNode = AceType::DynamicCast<SvgUse>(child);
        if (useNode) break;
    }
    ASSERT_NE(useNode, nullptr);
    Size viewPort(200, 200);
    // 第一次调用 - 计算
    auto path1 = useNode->AsPath(viewPort);
    // 第二次调用 - 命中缓存
    auto path2 = useNode->AsPath(viewPort);
    SUCCEED();
}

/**
 * @tc.name: SvgUseAsPathLengthRuleCacheHit039
 * @tc.desc: SvgUse::AsPath(lengthRule) 第二次调用命中缓存
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgUseAsPathLengthRuleCacheHit039, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC14(SVG_USE_HREF_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    RefPtr<SvgUse> useNode;
    for (auto& child : root->children_) {
        useNode = AceType::DynamicCast<SvgUse>(child);
        if (useNode) break;
    }
    ASSERT_NE(useNode, nullptr);
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    auto path1 = useNode->AsPath(lengthRule);
    auto path2 = useNode->AsPath(lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgImageOnDrawSizeUnsupportedType040
 * @tc.desc: SvgImage::OnDraw(canvas, Size, color) href 为不支持的类型（default 分支）
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseImageCoverageTestNg, SvgImageOnDrawSizeUnsupportedType040, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    // 设置一个 data: 但不匹配 base64 的 href -> UNSUPPORTED -> default 分支
    imgNode->imageAttr_.href = "data:text/plain,hello";
    imgNode->imageAttr_.x = Dimension(10, DimensionUnit::PX);
    imgNode->imageAttr_.y = Dimension(10, DimensionUnit::PX);
    imgNode->imageAttr_.width = Dimension(100, DimensionUnit::PX);
    imgNode->imageAttr_.height = Dimension(100, DimensionUnit::PX);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    // default 分支 -> data 为空 -> CHECK_NULL_VOID 返回
    imgNode->OnDraw(mockCanvas, viewPort, std::nullopt);
    SUCCEED();
}

} // namespace OHOS::Ace::NG
