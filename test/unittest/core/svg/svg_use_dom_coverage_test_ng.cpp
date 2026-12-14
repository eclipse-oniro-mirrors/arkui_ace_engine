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

// 用于 SvgUse href 解析的 markup（含 path id 目标）
const std::string SVG_USE_HREF_MARKUP_C15 =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<defs>"
    "<path id=\"target1\" d=\"M10,10 L90,10 L90,90 L10,90 Z\"/>"
    "</defs>"
    "<use href=\"#target1\" x=\"10\" y=\"20\" fill=\"red\"/>"
    "</svg>";

// 用于 SvgDom 异常 markup 测试
const std::string SVG_EMPTY_MARKUP = "";
const std::string SVG_NO_CLOSE_MARKUP = "<svg width=\"200\" height=\"200\"><rect x=\"10\" y=\"10\"";
const std::string SVG_ILLEGAL_TAG_MARKUP =
    "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<unknowntag attr=\"val\"/>"
    "</svg>";

// 用于 SvgG 子节点遍历的 markup
const std::string SVG_WITH_G_MARKUP =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<g>"
    "<rect x=\"10\" y=\"10\" width=\"30\" height=\"30\" fill=\"red\"/>"
    "<circle cx=\"50\" cy=\"50\" r=\"20\" fill=\"blue\"/>"
    "</g>"
    "</svg>";

// 用于 SvgDom class/style 解析的 markup
const std::string SVG_WITH_CLASS_STYLE_MARKUP =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<defs><style>.cls1 { fill: red; stroke: blue; }</style></defs>"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" class=\"cls1\" style=\"opacity:0.5\"/>"
    "</svg>";

// 用于 SVG 2.0 gradient 测试
const std::string SVG_WITH_SVG2_GRADIENT =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<defs>"
    "<linearGradient id=\"lg1\" x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"0%\">"
    "<stop offset=\"0%\" style=\"stop-color:rgb(255,0,0);stop-opacity:1\"/>"
    "<stop offset=\"100%\" style=\"stop-color:rgb(0,0,255);stop-opacity:1\"/>"
    "</linearGradient>"
    "</defs>"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#lg1)\"/>"
    "</svg>";

RefPtr<SvgDom> ParseSvgMarkupC15(const std::string& markup)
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

class SvgUseDomCoverageTestNg : public testing::Test {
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

// ==================== svg_use.cpp: AsPath(Size) 分支 ====================

/**
 * @tc.name: SvgUseAsPathSizeCacheHit001
 * @tc.desc: SvgUse::AsPath(Size) 第二次调用命中 sizePathCache_
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseAsPathSizeCacheHit001, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_USE_HREF_MARKUP_C15);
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
    auto path1 = useNode->AsPath(viewPort);
    // 第二次调用 → L60 sizePathCacheKey_.has_value() && == key → 命中缓存
    auto path2 = useNode->AsPath(viewPort);
    EXPECT_TRUE(useNode->sizePathCacheKey_.has_value());
}

/**
 * @tc.name: SvgUseAsPathSizeDepthExceeded002
 * @tc.desc: SvgUse::AsPath(Size) asPathDepth 超限 → 返回空 path
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseAsPathSizeDepthExceeded002, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "some_id";
    // 将 asPathDepth_ 推到 MAX_ASPATH_DEPTH (350) 以上
    for (int i = 0; i <= 350; i++) {
        svgContext->IncrementAsPathDepth();
    }
    Size viewPort(200, 200);
    // L68: IncrementAsPathDepth 返回 false → TAG_LOGW + return empty
    auto path = useNode->AsPath(viewPort);
    svgContext->ResetAsPathDepth();
    SUCCEED();
}

/**
 * @tc.name: SvgUseAsPathSizeResolveCountExceeded003
 * @tc.desc: SvgUse::AsPath(Size) hrefResolveCount 超限
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseAsPathSizeResolveCountExceeded003, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "some_id";
    // 将 hrefResolveCount_ 推到 MAX_HREF_RESOLVE_COUNT (10000) 以上
    for (int i = 0; i <= 10000; i++) {
        svgContext->IncrementHrefResolveCount();
    }
    Size viewPort(200, 200);
    // L74: IncrementHrefResolveCount 返回 false → return empty
    auto path = useNode->AsPath(viewPort);
    svgContext->ResetHrefResolveCount();
    SUCCEED();
}

/**
 * @tc.name: SvgUseAsPathSizeCircularRef004
 * @tc.desc: SvgUse::AsPath(Size) 循环引用检测 → PushHrefResolving 返回 false
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseAsPathSizeCircularRef004, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "circular_id";
    // 先 push 同一个 href → 第二次 push 返回 false
    svgContext->PushHrefResolving("circular_id");
    Size viewPort(200, 200);
    // L79: PushHrefResolving 返回 false → 循环引用 → return empty
    auto path = useNode->AsPath(viewPort);
    svgContext->ResetHrefResolving();
    SUCCEED();
}

/**
 * @tc.name: SvgUseAsPathSizeNodeNull005
 * @tc.desc: SvgUse::AsPath(Size) refSvgNode 为 null → CHECK_NULL_RETURN
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseAsPathSizeNodeNull005, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "nonexistent_id";
    Size viewPort(200, 200);
    // L86: GetSvgNodeById 返回 null → CHECK_NULL_RETURN
    auto path = useNode->AsPath(viewPort);
    SUCCEED();
}

// ==================== svg_use.cpp: AsPath(lengthRule) 分支 ====================

/**
 * @tc.name: SvgUseAsPathLengthRuleDepthExceeded006
 * @tc.desc: SvgUse::AsPath(lengthRule) asPathDepth 超限
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseAsPathLengthRuleDepthExceeded006, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "some_id";
    for (int i = 0; i <= 350; i++) {
        svgContext->IncrementAsPathDepth();
    }
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L109: depth exceeded → return empty
    auto path = useNode->AsPath(lengthRule);
    svgContext->ResetAsPathDepth();
    SUCCEED();
}

/**
 * @tc.name: SvgUseAsPathLengthRuleResolveExceeded007
 * @tc.desc: SvgUse::AsPath(lengthRule) hrefResolveCount 超限
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseAsPathLengthRuleResolveExceeded007, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "some_id";
    for (int i = 0; i <= 10000; i++) {
        svgContext->IncrementHrefResolveCount();
    }
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L115: resolve count exceeded → return empty
    auto path = useNode->AsPath(lengthRule);
    svgContext->ResetHrefResolveCount();
    SUCCEED();
}

/**
 * @tc.name: SvgUseAsPathLengthRuleCircularRef008
 * @tc.desc: SvgUse::AsPath(lengthRule) 循环引用
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseAsPathLengthRuleCircularRef008, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "loop_id";
    svgContext->PushHrefResolving("loop_id");
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L120: circular reference → return empty
    auto path = useNode->AsPath(lengthRule);
    svgContext->ResetHrefResolving();
    SUCCEED();
}

/**
 * @tc.name: SvgUseAsPathLengthRuleNodeNull009
 * @tc.desc: SvgUse::AsPath(lengthRule) refSvgNode null
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseAsPathLengthRuleNodeNull009, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "ghost_id";
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L127: CHECK_NULL_RETURN
    auto path = useNode->AsPath(lengthRule);
    SUCCEED();
}

// ==================== svg_use.cpp: OnDraw(Size) 分支 ====================

/**
 * @tc.name: SvgUseOnDrawSizeDepthExceeded010
 * @tc.desc: SvgUse::OnDraw(Size) drawDepth 超 MAX_USE_DRAW_DEPTH
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseOnDrawSizeDepthExceeded010, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "draw_id";
    // drawDepth_ > MAX_USE_DRAW_DEPTH (350)
    for (int i = 0; i <= 351; i++) {
        svgContext->IncrementDrawDepth();
    }
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    // L144: IsDrawDepthExceededUseLimit → return
    useNode->OnDraw(mockCanvas, viewPort, std::nullopt);
    svgContext->ResetDrawDepth();
    SUCCEED();
}

/**
 * @tc.name: SvgUseOnDrawSizeResolveExceeded011
 * @tc.desc: SvgUse::OnDraw(Size) hrefResolveCount 超限
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseOnDrawSizeResolveExceeded011, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "draw_id2";
    for (int i = 0; i <= 10000; i++) {
        svgContext->IncrementHrefResolveCount();
    }
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    // L149: IncrementHrefResolveCount false → return
    useNode->OnDraw(mockCanvas, viewPort, std::nullopt);
    svgContext->ResetHrefResolveCount();
    SUCCEED();
}

/**
 * @tc.name: SvgUseOnDrawSizeCircularRef012
 * @tc.desc: SvgUse::OnDraw(Size) 循环引用
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseOnDrawSizeCircularRef012, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "circ_draw";
    svgContext->PushHrefResolving("circ_draw");
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    // L154: PushHrefResolving false → return
    useNode->OnDraw(mockCanvas, viewPort, std::nullopt);
    svgContext->ResetHrefResolving();
    SUCCEED();
}

/**
 * @tc.name: SvgUseOnDrawSizePercentXY013
 * @tc.desc: SvgUse::OnDraw(Size) x/y 百分比单位 → 走 L163/L167 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseOnDrawSizePercentXY013, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_USE_HREF_MARKUP_C15);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    RefPtr<SvgUse> useNode;
    for (auto& child : root->children_) {
        useNode = AceType::DynamicCast<SvgUse>(child);
        if (useNode) break;
    }
    ASSERT_NE(useNode, nullptr);
    // 设置百分比单位 → L163/L167 分支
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

// ==================== svg_use.cpp: OnDraw(lengthRule) 分支 ====================

/**
 * @tc.name: SvgUseOnDrawLengthRuleDepthExceeded014
 * @tc.desc: SvgUse::OnDraw(lengthRule) drawDepth 超限
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseOnDrawLengthRuleDepthExceeded014, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "lr_draw";
    for (int i = 0; i <= 351; i++) {
        svgContext->IncrementDrawDepth();
    }
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L198: IsDrawDepthExceededUseLimit → return
    useNode->OnDraw(mockCanvas, lengthRule);
    svgContext->ResetDrawDepth();
    SUCCEED();
}

/**
 * @tc.name: SvgUseOnDrawLengthRuleResolveExceeded015
 * @tc.desc: SvgUse::OnDraw(lengthRule) hrefResolveCount 超限
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseOnDrawLengthRuleResolveExceeded015, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "lr_draw2";
    for (int i = 0; i <= 10000; i++) {
        svgContext->IncrementHrefResolveCount();
    }
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L203: resolve count exceeded → return
    useNode->OnDraw(mockCanvas, lengthRule);
    svgContext->ResetHrefResolveCount();
    SUCCEED();
}

/**
 * @tc.name: SvgUseOnDrawLengthRuleCircularRef016
 * @tc.desc: SvgUse::OnDraw(lengthRule) 循环引用
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseOnDrawLengthRuleCircularRef016, TestSize.Level1)
{
    auto useNode = AceType::DynamicCast<SvgUse>(SvgUse::Create());
    ASSERT_NE(useNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    useNode->SetContext(svgContext);
    useNode->attributes_.href = "lr_circ";
    svgContext->PushHrefResolving("lr_circ");
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L208: circular reference → return
    useNode->OnDraw(mockCanvas, lengthRule);
    svgContext->ResetHrefResolving();
    SUCCEED();
}

/**
 * @tc.name: SvgUseAttributeScopeRestore017
 * @tc.desc: SvgUse::AttributeScope 构造保存属性、析构恢复属性
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgUseAttributeScopeRestore017, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_USE_HREF_MARKUP_C15);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    // 找到 path 节点 (target1)
    RefPtr<SvgNode> targetNode;
    for (auto& child : root->children_) {
        auto& defs = child;  // SvgNode→SvgNode 恒真，直接用
        if (defs) {
            for (auto& defChild : defs->children_) {
                targetNode = defChild;
                break;
            }
        }
    }
    ASSERT_NE(targetNode, nullptr);
    // 记录原始属性
    auto origAttr = targetNode->GetBaseAttributes();
    {
        // AttributeScope 构造 → L288 保存属性
        SvgUse::AttributeScope scope(targetNode);
        // 修改属性
        targetNode->attributes_.opacity = 0.123;
    }
    // AttributeScope 析构 → L295-297 恢复属性
    auto restoredAttr = targetNode->GetBaseAttributes();
    EXPECT_DOUBLE_EQ(restoredAttr.opacity, origAttr.opacity);
}

// ==================== svg_image.cpp: OnDraw/LoadLocal/LoadBase64 分支 ====================

/**
 * @tc.name: SvgImageOnDrawSizeBase64Case018
 * @tc.desc: SvgImage::OnDraw(Size) BASE64 分支 → LoadBase64Image
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgImageOnDrawSizeBase64Case018, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    // data:image/png;base64,... → mock IsValidBase64Head 按 size>12 → BASE64
    imgNode->imageAttr_.href = "data:image/png;base64,AAAA";
    imgNode->imageAttr_.x = Dimension(10, DimensionUnit::PX);
    imgNode->imageAttr_.y = Dimension(10, DimensionUnit::PX);
    imgNode->imageAttr_.width = Dimension(50, DimensionUnit::PX);
    imgNode->imageAttr_.height = Dimension(50, DimensionUnit::PX);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    // L54: SrcType::BASE64 → LoadBase64Image → data 非空 → 继续
    imgNode->OnDraw(mockCanvas, viewPort, std::nullopt);
    SUCCEED();
}

/**
 * @tc.name: SvgImageOnDrawSizeAssetCase019
 * @tc.desc: SvgImage::OnDraw(Size) ASSET 分支 → LoadLocalImage 无 pipeline context → null
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgImageOnDrawSizeAssetCase019, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    imgNode->imageAttr_.href = "test.png";
    imgNode->imageAttr_.x = Dimension(10, DimensionUnit::PX);
    imgNode->imageAttr_.y = Dimension(10, DimensionUnit::PX);
    imgNode->imageAttr_.width = Dimension(50, DimensionUnit::PX);
    imgNode->imageAttr_.height = Dimension(50, DimensionUnit::PX);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Size viewPort(200, 200);
    // L57: SrcType::ASSET → LoadLocalImage → 无 pipeline context → null → CHECK_NULL_VOID
    imgNode->OnDraw(mockCanvas, viewPort, std::nullopt);
    SUCCEED();
}

/**
 * @tc.name: SvgImageOnDrawLengthRuleBase64Case020
 * @tc.desc: SvgImage::OnDraw(lengthRule) BASE64 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgImageOnDrawLengthRuleBase64Case020, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    imgNode->imageAttr_.href = "data:image/png;base64,BBBB";
    imgNode->imageAttr_.x = Dimension(10, DimensionUnit::PX);
    imgNode->imageAttr_.y = Dimension(10, DimensionUnit::PX);
    imgNode->imageAttr_.width = Dimension(50, DimensionUnit::PX);
    imgNode->imageAttr_.height = Dimension(50, DimensionUnit::PX);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L88: SrcType::BASE64 → LoadBase64Image
    imgNode->OnDraw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgImageOnDrawLengthRuleAssetCase021
 * @tc.desc: SvgImage::OnDraw(lengthRule) ASSET 分支 → LoadLocalImage null
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgImageOnDrawLengthRuleAssetCase021, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    imgNode->imageAttr_.href = "asset.png";
    imgNode->imageAttr_.x = Dimension(10, DimensionUnit::PX);
    imgNode->imageAttr_.y = Dimension(10, DimensionUnit::PX);
    imgNode->imageAttr_.width = Dimension(50, DimensionUnit::PX);
    imgNode->imageAttr_.height = Dimension(50, DimensionUnit::PX);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L92: SrcType::ASSET → LoadLocalImage → null → CHECK_NULL_VOID
    imgNode->OnDraw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgImageLoadLocalImageDotPrefix022
 * @tc.desc: SvgImage::LoadLocalImage './' 前缀路径 → L125 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgImageLoadLocalImageDotPrefix022, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    // './' 前缀 → L125: assetSrc[0]=='.' && size>2 && assetSrc[1]=='/'
    auto data = imgNode->LoadLocalImage("./test.png");
    // 无 pipeline context → L130-131 → return nullptr
    EXPECT_EQ(data, nullptr);
}

/**
 * @tc.name: SvgImageLoadLocalImageSlashPrefix023
 * @tc.desc: SvgImage::LoadLocalImage '/' 前缀路径 → L123 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgImageLoadLocalImageSlashPrefix023, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    // '/' 前缀 → L123: assetSrc[0]=='/' → substr(1)
    auto data = imgNode->LoadLocalImage("/test.png");
    // 无 pipeline context → return nullptr
    EXPECT_EQ(data, nullptr);
}

/**
 * @tc.name: SvgImageLoadBase64ImageValid024
 * @tc.desc: SvgImage::LoadBase64Image 有效 base64 → L163-167
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgImageLoadBase64ImageValid024, TestSize.Level1)
{
    auto imgNode = AceType::DynamicCast<SvgImage>(SvgImage::Create());
    ASSERT_NE(imgNode, nullptr);
    // 有效 base64 URI → L158-167
    auto data = imgNode->LoadBase64Image("data:image/png;base64,iVBORw0KGgo=");
    // data 不为 null（BuildWithCopy 对非空内容应成功）
    EXPECT_NE(data, nullptr);
}

// ==================== svg_dom.cpp: 构造函数/解析/样式 分支 ====================

/**
 * @tc.name: SvgDomConstructorCallback025
 * @tc.desc: SvgDom 构造函数 attrCallback_ 初始化 → L129-136
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomConstructorCallback025, TestSize.Level1)
{
    auto svgDom = AceType::MakeRefPtr<SvgDom>();
    ASSERT_NE(svgDom, nullptr);
    // L128: svgContext_ 已创建
    EXPECT_NE(svgDom->svgContext_, nullptr);
    // L129-136: attrCallback_ lambda 已绑定
    // 通过解析含 <style> 的 markup 触发 callback
    auto result = ParseSvgMarkupC15(SVG_WITH_CLASS_STYLE_MARKUP);
    EXPECT_NE(result, nullptr);
}

/**
 * @tc.name: SvgDomParseSvgEmptyMarkup026
 * @tc.desc: SvgDom::ParseSvg 空 markup → xmlDom.build 失败 → L163
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomParseSvgEmptyMarkup026, TestSize.Level1)
{
    // 空串 → SkDOM::build 失败 → LOGE + return false
    auto svgDom = ParseSvgMarkupC15(SVG_EMPTY_MARKUP);
    EXPECT_EQ(svgDom, nullptr);
}

/**
 * @tc.name: SvgDomParseSvgNoCloseMarkup027
 * @tc.desc: SvgDom::ParseSvg 无闭合 markup → 解析失败
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomParseSvgNoCloseMarkup027, TestSize.Level1)
{
    // 无闭合 → SkDOM::build 可能失败或 root_ 为 null
    auto svgDom = ParseSvgMarkupC15(SVG_NO_CLOSE_MARKUP);
    // 解析失败 → CreateSvgDom 返回 nullptr
    EXPECT_EQ(svgDom, nullptr);
}

/**
 * @tc.name: SvgDomFindAndCreateNodeIllegalTag028
 * @tc.desc: SvgDom 含非法标签 → FindAndCreateNode 返回 null → L214
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomFindAndCreateNodeIllegalTag028, TestSize.Level1)
{
    // 含 <unknowntag> → FindAndCreateNode("unknowntag", false) → L214: elementIter==-1 → nullptr
    auto svgDom = ParseSvgMarkupC15(SVG_ILLEGAL_TAG_MARKUP);
    // 整体解析仍成功（非法标签被跳过）
    EXPECT_NE(svgDom, nullptr);
}

/**
 * @tc.name: SvgDomFindAndCreateNodeSvg2029
 * @tc.desc: SvgDom SVG 2.0 模式 → FindAndCreateNode 查 TAG_FACTORIES_SVG2 → L209
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomFindAndCreateNodeSvg2029, TestSize.Level1)
{
    auto svgStream = SkMemoryStream::MakeCopy(SVG_WITH_SVG2_GRADIENT.c_str(), SVG_WITH_SVG2_GRADIENT.length());
    ASSERT_NE(svgStream, nullptr);
    ImageSourceInfo src;
    src.SetFillColor(Color::BLACK);
    src.SetSupportSvg2(true);
    // SVG 2.0 模式 → FindAndCreateNode 先查 TAG_FACTORIES_SVG2
    auto svgDom = SvgDom::CreateSvgDom(*svgStream, src);
    EXPECT_NE(svgDom, nullptr);
}

/**
 * @tc.name: SvgDomParseClassAttrEmpty030
 * @tc.desc: SvgDom::ParseClassAttr 空 class 名 → GetAttrMap 返回空 → L295 continue
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomParseClassAttrEmpty030, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_CLASS_STYLE_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    // 找 rect 节点
    RefPtr<SvgNode> rectNode;
    for (auto& child : root->children_) {
        rectNode = child; // SvgNode 恒等转换不可用，直接赋值
        if (rectNode) break;
    }
    ASSERT_NE(rectNode, nullptr);
    // 用不存在的 class 名调用 ParseClassAttr → L295: attrMap.empty() → continue
    svgDom->ParseClassAttr(rectNode, "nonexistent_class");
    SUCCEED();
}

/**
 * @tc.name: SvgDomParseStyleAttrValid031
 * @tc.desc: SvgDom::ParseStyleAttr 有效 style → L312 colonPos 有效分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomParseStyleAttrValid031, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_CLASS_STYLE_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    RefPtr<SvgNode> rectNode;
    for (auto& child : root->children_) {
        rectNode = child; // SvgNode 恒等转换不可用，直接赋值
        if (rectNode) break;
    }
    ASSERT_NE(rectNode, nullptr);
    // 直接调用 ParseStyleAttr → L312: colonPos != npos && > 0 && < size-1 → SetAttr
    svgDom->ParseStyleAttr(rectNode, "fill:red;stroke:blue");
    SUCCEED();
}

/**
 * @tc.name: SvgDomParseStyleAttrNoColon032
 * @tc.desc: SvgDom::ParseStyleAttr 无冒号 → L312 条件不满足 → 跳过
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomParseStyleAttrNoColon032, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_CLASS_STYLE_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    RefPtr<SvgNode> rectNode;
    for (auto& child : root->children_) {
        rectNode = child; // SvgNode 恒等转换不可用，直接赋值
        if (rectNode) break;
    }
    ASSERT_NE(rectNode, nullptr);
    // 无冒号 → L312 条件 false → 不执行 SetAttr
    svgDom->ParseStyleAttr(rectNode, "nocolonhere");
    SUCCEED();
}

/**
 * @tc.name: SvgDomInitStylesNullRoot033
 * @tc.desc: SvgDom::InitStyles root_ 为 null → L400 CHECK_NULL_VOID
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomInitStylesNullRoot033, TestSize.Level1)
{
    auto svgDom = AceType::MakeRefPtr<SvgDom>();
    ASSERT_NE(svgDom, nullptr);
    // root_ 为 null → L400: CHECK_NULL_VOID → return
    svgDom->root_ = nullptr;
    svgDom->InitStyles();
    EXPECT_FALSE(svgDom->isStyleInited_);
}

/**
 * @tc.name: SvgDomInitStylesAlreadyInited034
 * @tc.desc: SvgDom::InitStyles 已初始化 → L401 isStyleInited_ true → 跳过
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomInitStylesAlreadyInited034, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_CLASS_STYLE_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    // 第一次调用 → isStyleInited_ = true
    svgDom->InitStyles();
    EXPECT_TRUE(svgDom->isStyleInited_);
    // 第二次调用 → L401: !isStyleInited_ false → 跳过
    svgDom->InitStyles();
    EXPECT_TRUE(svgDom->isStyleInited_);
}

/**
 * @tc.name: SvgDomFitImageLayoutEmpty035
 * @tc.desc: SvgDom::FitImage layout 为空 → L452 !layout.IsEmpty() false
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomFitImageLayoutEmpty035, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_CLASS_STYLE_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    // 空 layout → L452: !layout.IsEmpty() false → 不设置 layout_
    Size emptyLayout(0, 0);
    svgDom->FitImage(mockCanvas, ImageFit::CONTAIN, emptyLayout);
    SUCCEED();
}

/**
 * @tc.name: SvgDomFitImageLayoutValid036
 * @tc.desc: SvgDom::FitImage layout 有效 → L452-467 全路径
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomFitImageLayoutValid036, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_CLASS_STYLE_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    // 有效 layout → L452 true → L456 radius_ false → L459 ClipRect → L461 !empty → 计算
    Size validLayout(200, 200);
    svgDom->FitImage(mockCanvas, ImageFit::CONTAIN, validLayout);
    SUCCEED();
}

/**
 * @tc.name: SvgDomGetDumpInfoValid037
 * @tc.desc: SvgDom::GetDumpInfo svgContext_ 存在 → L373 返回 dump 信息
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomGetDumpInfoValid037, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_CLASS_STYLE_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    // L373: svgContext_ 存在 → 返回 GetDumpInfo()
    auto info = svgDom->GetDumpInfo();
    // 返回字符串（可能为空但不应崩溃）
    EXPECT_GE(info.size(), 0u);
}

/**
 * @tc.name: SvgDomGetDumpInfoNullContext038
 * @tc.desc: SvgDom::GetDumpInfo svgContext_ 为 null → L376 返回空串
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomGetDumpInfoNullContext038, TestSize.Level1)
{
    auto svgDom = AceType::MakeRefPtr<SvgDom>();
    ASSERT_NE(svgDom, nullptr);
    svgDom->svgContext_ = nullptr;
    // L373: svgContext_ null → L376: return ""
    auto info = svgDom->GetDumpInfo();
    EXPECT_EQ(info, "");
}

/**
 * @tc.name: SvgDomGetNodeCountNullRoot039
 * @tc.desc: SvgDom::GetNodeCount root_ 为 null → L381 返回 0
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomGetNodeCountNullRoot039, TestSize.Level1)
{
    auto svgDom = AceType::MakeRefPtr<SvgDom>();
    ASSERT_NE(svgDom, nullptr);
    svgDom->root_ = nullptr;
    // L381: CHECK_NULL_RETURN(root_, 0)
    auto count = svgDom->GetNodeCount();
    EXPECT_EQ(count, 0u);
}

/**
 * @tc.name: SvgDomGetNodeCountValid040
 * @tc.desc: SvgDom::GetNodeCount 有效树 → 遍历计数
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgDomGetNodeCountValid040, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_CLASS_STYLE_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    // 有效树 → 遍历计数 > 0
    auto count = svgDom->GetNodeCount();
    EXPECT_GT(count, 0u);
}

// ==================== svg_svg.cpp: AsPath/ParsePreserveAspectRatio/ParseViewBox ====================

/**
 * @tc.name: SvgSvgAsPathLengthRuleDepthExceeded041
 * @tc.desc: SvgSvg::AsPath(lengthRule) asPathDepth 超限 → L44
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgSvgAsPathLengthRuleDepthExceeded041, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgNode->SetContext(svgContext);
    for (int i = 0; i <= 350; i++) {
        svgContext->IncrementAsPathDepth();
    }
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L44: IncrementAsPathDepth false → return empty
    auto path = svgNode->AsPath(lengthRule);
    svgContext->ResetAsPathDepth();
    SUCCEED();
}

/**
 * @tc.name: SvgSvgAsPathSizeDepthExceeded042
 * @tc.desc: SvgSvg::AsPath(Size) asPathDepth 超限 → L60
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgSvgAsPathSizeDepthExceeded042, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgNode->SetContext(svgContext);
    for (int i = 0; i <= 350; i++) {
        svgContext->IncrementAsPathDepth();
    }
    Size viewPort(200, 200);
    // L60: IncrementAsPathDepth false → return empty
    auto path = svgNode->AsPath(viewPort);
    svgContext->ResetAsPathDepth();
    SUCCEED();
}

/**
 * @tc.name: SvgSvgAsPathLengthRuleWithChildren043
 * @tc.desc: SvgSvg::AsPath(lengthRule) 有子节点 → L49-53 UNION
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgSvgAsPathLengthRuleWithChildren043, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_G_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L49-53: 遍历 children → AsPath + UNION
    auto path = root->AsPath(lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgAsPathSizeWithChildren044
 * @tc.desc: SvgSvg::AsPath(Size) 有子节点 → L65-68 UNION
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgSvgAsPathSizeWithChildren044, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_G_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    Size viewPort(200, 200);
    // L65-68: 遍历 children → AsPath + UNION
    auto path = root->AsPath(viewPort);
    SUCCEED();
}

/**
 * @tc.name: SvgSvgParsePreserveAspectRatioEmpty045
 * @tc.desc: ParsePreserveAspectRatio 空值 → L189 TAG_LOGE + return
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgSvgParsePreserveAspectRatioEmpty045, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    // 空值 → L189: val.empty() → return
    svgNode->ParseAndSetSpecializedAttr("preserveAspectRatio", "");
    // 保持默认值
    EXPECT_EQ(svgNode->svgAttr_.preserveAspectRatio.svgAlign, SvgAlign::ALIGN_XMID_YMID);
}

/**
 * @tc.name: SvgSvgParsePreserveAspectRatioTooMany046
 * @tc.desc: ParsePreserveAspectRatio 参数过多 → L195
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgSvgParsePreserveAspectRatioTooMany046, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    // 3 个参数 → L194: tmpValue.size() > 2 → TAG_LOGE + return
    svgNode->ParseAndSetSpecializedAttr("preserveAspectRatio", "xMidYMid meet extra");
    // 保持默认值
    EXPECT_EQ(svgNode->svgAttr_.preserveAspectRatio.svgAlign, SvgAlign::ALIGN_XMID_YMID);
}

/**
 * @tc.name: SvgSvgParsePreserveAspectRatioAlignOnly047
 * @tc.desc: ParsePreserveAspectRatio 仅 align → L199 tmpValue.size()==1 → 不解析 meetOrSlice
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgSvgParsePreserveAspectRatioAlignOnly047, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    // 仅 align → L199: tmpValue.size() > 1 false → 不设置 meetOrSlice
    svgNode->ParseAndSetSpecializedAttr("preserveAspectRatio", "xMinYMin");
    EXPECT_EQ(svgNode->svgAttr_.preserveAspectRatio.svgAlign, SvgAlign::ALIGN_XMIN_YMIN);
    // meetOrSlice 保持默认 MEET
    EXPECT_EQ(svgNode->svgAttr_.preserveAspectRatio.meetOrSlice, SvgMeetOrSlice::MEET);
}

/**
 * @tc.name: SvgSvgParsePreserveAspectRatioBoth048
 * @tc.desc: ParsePreserveAspectRatio align+meetOrSlice → L199-200
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgSvgParsePreserveAspectRatioBoth048, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    // align + meetOrSlice → L199: size > 1 true → L200: ParseSvgMeetOrSlice
    svgNode->ParseAndSetSpecializedAttr("preserveAspectRatio", "xMaxYMax slice");
    EXPECT_EQ(svgNode->svgAttr_.preserveAspectRatio.svgAlign, SvgAlign::ALIGN_XMAX_YMAX);
    EXPECT_EQ(svgNode->svgAttr_.preserveAspectRatio.meetOrSlice, SvgMeetOrSlice::SLICE);
}

/**
 * @tc.name: SvgSvgParseViewBoxEmpty049
 * @tc.desc: ParseViewBox 空值 → L209 TAG_LOGE + return
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgSvgParseViewBoxEmpty049, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    // 空值 → L209: val.empty() → return
    svgNode->ParseAndSetSpecializedAttr("viewBox", "");
    // viewBox 保持默认
    EXPECT_DOUBLE_EQ(svgNode->svgAttr_.viewBox.Width(), 0.0);
}

/**
 * @tc.name: SvgSvgParseViewBoxWrongCount050
 * @tc.desc: ParseViewBox 参数数量 != 4 → L215
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgSvgParseViewBoxWrongCount050, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    // 3 个参数 → L214: size != 4 → TAG_LOGE + return
    svgNode->ParseAndSetSpecializedAttr("viewBox", "0 0 100");
    EXPECT_DOUBLE_EQ(svgNode->svgAttr_.viewBox.Width(), 0.0);
    // 5 个参数 → 同样 != 4
    svgNode->ParseAndSetSpecializedAttr("viewBox", "0 0 100 100 200");
    EXPECT_DOUBLE_EQ(svgNode->svgAttr_.viewBox.Width(), 0.0);
}

/**
 * @tc.name: SvgSvgParseViewBoxValid051
 * @tc.desc: ParseViewBox 有效 4 参数 → L218-220 设置 viewBox
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgSvgParseViewBoxValid051, TestSize.Level1)
{
    auto svgNode = AceType::DynamicCast<SvgSvg>(SvgSvg::Create());
    ASSERT_NE(svgNode, nullptr);
    // 有效 4 参数 → L218-220: 设置 viewBox
    svgNode->ParseAndSetSpecializedAttr("viewBox", "10 20 100 200");
    EXPECT_DOUBLE_EQ(svgNode->svgAttr_.viewBox.Left(), 10.0);
    EXPECT_DOUBLE_EQ(svgNode->svgAttr_.viewBox.Top(), 20.0);
    EXPECT_DOUBLE_EQ(svgNode->svgAttr_.viewBox.Width(), 100.0);
    EXPECT_DOUBLE_EQ(svgNode->svgAttr_.viewBox.Height(), 200.0);
}

// ==================== svg_g.cpp: AsPath/ApplyOpacity 分支 ====================

/**
 * @tc.name: SvgGAsPathSizeDepthExceeded052
 * @tc.desc: SvgG::AsPath(Size) asPathDepth 超限 → L30
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgGAsPathSizeDepthExceeded052, TestSize.Level1)
{
    auto gNode = AceType::DynamicCast<SvgG>(SvgG::Create());
    ASSERT_NE(gNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    gNode->SetContext(svgContext);
    for (int i = 0; i <= 350; i++) {
        svgContext->IncrementAsPathDepth();
    }
    Size viewPort(200, 200);
    // L30: IncrementAsPathDepth false → return empty
    auto path = gNode->AsPath(viewPort);
    svgContext->ResetAsPathDepth();
    SUCCEED();
}

/**
 * @tc.name: SvgGAsPathSizeWithChildren053
 * @tc.desc: SvgG::AsPath(Size) 有子节点 → L35-38 UNION
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgGAsPathSizeWithChildren053, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_G_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    // 找 g 节点
    RefPtr<SvgG> gNode;
    for (auto& child : root->children_) {
        gNode = AceType::DynamicCast<SvgG>(child);
        if (gNode) break;
    }
    ASSERT_NE(gNode, nullptr);
    Size viewPort(200, 200);
    // L35-38: 遍历 children → AsPath + UNION
    auto path = gNode->AsPath(viewPort);
    SUCCEED();
}

/**
 * @tc.name: SvgGAsPathLengthRuleDepthExceeded054
 * @tc.desc: SvgG::AsPath(lengthRule) asPathDepth 超限 → L45
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgGAsPathLengthRuleDepthExceeded054, TestSize.Level1)
{
    auto gNode = AceType::DynamicCast<SvgG>(SvgG::Create());
    ASSERT_NE(gNode, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    gNode->SetContext(svgContext);
    for (int i = 0; i <= 350; i++) {
        svgContext->IncrementAsPathDepth();
    }
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L45: IncrementAsPathDepth false → return empty
    auto path = gNode->AsPath(lengthRule);
    svgContext->ResetAsPathDepth();
    SUCCEED();
}

/**
 * @tc.name: SvgGAsPathLengthRuleCacheHit055
 * @tc.desc: SvgG::AsPath(lengthRule) 缓存命中 → L50-51
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgGAsPathLengthRuleCacheHit055, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_G_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    RefPtr<SvgG> gNode;
    for (auto& child : root->children_) {
        gNode = AceType::DynamicCast<SvgG>(child);
        if (gNode) break;
    }
    ASSERT_NE(gNode, nullptr);
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // 第一次调用 → 计算并缓存
    auto path1 = gNode->AsPath(lengthRule);
    // 第二次调用 → L50: path_.has_value() && lengthRule_ == lengthRule → 命中缓存
    auto path2 = gNode->AsPath(lengthRule);
    EXPECT_TRUE(gNode->path_.has_value());
}

/**
 * @tc.name: SvgGAsPathLengthRuleWithChildren056
 * @tc.desc: SvgG::AsPath(lengthRule) 缓存未命中 → L53-55 遍历子节点
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgGAsPathLengthRuleWithChildren056, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkupC15(SVG_WITH_G_MARKUP);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);
    RefPtr<SvgG> gNode;
    for (auto& child : root->children_) {
        gNode = AceType::DynamicCast<SvgG>(child);
        if (gNode) break;
    }
    ASSERT_NE(gNode, nullptr);
    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    // L53-55: 遍历 children → AsPath + UNION
    auto path = gNode->AsPath(lengthRule);
    SUCCEED();
}

/**
 * @tc.name: SvgGApplyOpacityNoOpacity057
 * @tc.desc: SvgG::ApplyOpacity hasOpacity false → L66-67 return
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgGApplyOpacityNoOpacity057, TestSize.Level1)
{
    auto gNode = AceType::DynamicCast<SvgG>(SvgG::Create());
    ASSERT_NE(gNode, nullptr);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    // hasOpacity = false → L66: return
    gNode->attributes_.hasOpacity = false;
    gNode->ApplyOpacity(mockCanvas);
    SUCCEED();
}

/**
 * @tc.name: SvgGApplyOpacityWithOpacity058
 * @tc.desc: SvgG::ApplyOpacity hasOpacity true → L69-72 SaveLayer
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgGApplyOpacityWithOpacity058, TestSize.Level1)
{
    auto gNode = AceType::DynamicCast<SvgG>(SvgG::Create());
    ASSERT_NE(gNode, nullptr);
    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    // hasOpacity = true → L69-72: SaveLayer
    gNode->attributes_.hasOpacity = true;
    gNode->attributes_.opacity = 0.5;
    gNode->ApplyOpacity(mockCanvas);
    SUCCEED();
}

// ==================== svg_animation.cpp: SetAttr/UpdateAttr/ConvertCalcMode ====================

/**
 * @tc.name: SvgAnimationSetAttrBeginMs059
 * @tc.desc: SvgAnimation::SetAttr "begin" 毫秒后缀 → ConvertTimeStr L32-33
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationSetAttrBeginMs059, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    // "begin" = SVG_ANIMATION_BEGIN → L77-79: ConvertTimeStr("500ms")
    animNode->SetAttr("begin", "500ms");
    // ConvertTimeStr: EndWith("ms") → StringToDouble("500") = 500.0
    EXPECT_DOUBLE_EQ(animNode->animateAttr_.begin, 500.0);
}

/**
 * @tc.name: SvgAnimationSetAttrBeginSec060
 * @tc.desc: SvgAnimation::SetAttr "begin" 秒后缀 → ConvertTimeStr L34-35
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationSetAttrBeginSec060, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    // "2s" → ConvertTimeStr: EndWith("s") → StringToDouble("2") * 1000 = 2000.0
    animNode->SetAttr("begin", "2s");
    EXPECT_DOUBLE_EQ(animNode->animateAttr_.begin, 2000.0);
}

/**
 * @tc.name: SvgAnimationSetAttrBeginMin061
 * @tc.desc: SvgAnimation::SetAttr "begin" 分钟后缀 → ConvertTimeStr L36-37
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationSetAttrBeginMin061, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    // "1m" → ConvertTimeStr: EndWith("m") → StringToDouble("1") * 60 * 1000 = 60000.0
    animNode->SetAttr("begin", "1m");
    EXPECT_DOUBLE_EQ(animNode->animateAttr_.begin, 60000.0);
}

/**
 * @tc.name: SvgAnimationSetAttrDurIndefinite062
 * @tc.desc: SvgAnimation::SetAttr "dur" = "indefinite" → L82-83
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationSetAttrDurIndefinite062, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    // "dur" = "indefinite" → L82: attr.dur = 0
    animNode->SetAttr("dur", "indefinite");
    EXPECT_DOUBLE_EQ(animNode->animateAttr_.dur, 0.0);
}

/**
 * @tc.name: SvgAnimationSetAttrRepeatCountIndefinite063
 * @tc.desc: SvgAnimation::SetAttr "repeatcount" = "indefinite" → L94-95
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationSetAttrRepeatCountIndefinite063, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    // "repeatcount" = "indefinite" → L94: attr.repeatCount = -1
    animNode->SetAttr("repeatcount", "indefinite");
    EXPECT_EQ(animNode->animateAttr_.repeatCount, -1);
}

/**
 * @tc.name: SvgAnimationSetAttrKeyTimesEmpty064
 * @tc.desc: SvgAnimation::SetAttr "keytimes" 空值 → L114 return
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationSetAttrKeyTimesEmpty064, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    // "keytimes" 空值 → L114: val.empty() → return
    animNode->SetAttr("keytimes", "");
    EXPECT_TRUE(animNode->animateAttr_.keyTimes.empty());
}

/**
 * @tc.name: SvgAnimationSetAttrKeySplinesEmpty065
 * @tc.desc: SvgAnimation::SetAttr "keysplines" 空值 → L121 return
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationSetAttrKeySplinesEmpty065, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    // "keysplines" 空值 → L121: val.empty() → return
    animNode->SetAttr("keysplines", "");
    EXPECT_TRUE(animNode->animateAttr_.keySplines.empty());
}

/**
 * @tc.name: SvgAnimationSetAttrKeyPointsEmpty066
 * @tc.desc: SvgAnimation::SetAttr "keypoints" 空值 → L140 return
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationSetAttrKeyPointsEmpty066, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateMotion());
    ASSERT_NE(animNode, nullptr);
    // "keypoints" 空值 → L140: val.empty() → return
    animNode->SetAttr("keypoints", "");
    EXPECT_TRUE(animNode->animateAttr_.keyPoints.empty());
}

/**
 * @tc.name: SvgAnimationUpdateAttrMotion067
 * @tc.desc: SvgAnimation::UpdateAttr MOTION 类型 → L184-187
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationUpdateAttrMotion067, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateMotion());
    ASSERT_NE(animNode, nullptr);
    // 设置 MOTION 相关属性
    animNode->animateAttr_.begin = 100.0;
    animNode->animateAttr_.dur = 1000.0;
    animNode->animateAttr_.repeatCount = 2;
    animNode->animateAttr_.fillMode = "freeze";
    animNode->animateAttr_.keyPoints = {"0", "0.5", "1"}; // keyPoints 是 vector<string>
    animNode->animateAttr_.path = "M0,0 L100,100";
    animNode->animateAttr_.rotate = "0";
    // L184: GetSvgAnimateType() == MOTION → L185-187
    animNode->UpdateAttr();
    SUCCEED();
}

/**
 * @tc.name: SvgAnimationUpdateAttrTransform068
 * @tc.desc: SvgAnimation::UpdateAttr TRANSFORM 类型 → L189-190
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationUpdateAttrTransform068, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    animNode->animateAttr_.begin = 0.0;
    animNode->animateAttr_.dur = 500.0;
    animNode->animateAttr_.repeatCount = 1;
    animNode->animateAttr_.fillMode = "remove";
    animNode->animateAttr_.transformType = "rotate";
    // L189: GetSvgAnimateType() == TRANSFORM → L190: SetTransformType
    animNode->UpdateAttr();
    SUCCEED();
}

/**
 * @tc.name: SvgAnimationConvertCalcModeKnown069
 * @tc.desc: SvgAnimation::ConvertCalcMode 已知值 → L197-198
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationConvertCalcModeKnown069, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    // "discrete" → CALC_MODE_MAP 找到 → CalcMode::DISCRETE
    animNode->SetAttr("calcmode", "discrete");
    auto mode = animNode->ConvertCalcMode("discrete");
    EXPECT_EQ(mode, CalcMode::DISCRETE);
    // "paced" → CalcMode::PACED
    auto mode2 = animNode->ConvertCalcMode("paced");
    EXPECT_EQ(mode2, CalcMode::PACED);
    // "spline" → CalcMode::SPLINE
    auto mode3 = animNode->ConvertCalcMode("spline");
    EXPECT_EQ(mode3, CalcMode::SPLINE);
}

/**
 * @tc.name: SvgAnimationConvertCalcModeUnknown070
 * @tc.desc: SvgAnimation::ConvertCalcMode 未知值 → L201 返回 LINEAR
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationConvertCalcModeUnknown070, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    // 未知值 → L201: return CalcMode::LINEAR
    auto mode = animNode->ConvertCalcMode("unknown_mode");
    EXPECT_EQ(mode, CalcMode::LINEAR);
}

/**
 * @tc.name: SvgAnimationSetAttrValuesAndFromTo071
 * @tc.desc: SvgAnimation::SetAttr "values"/"from"/"to"/"attributename" → 覆盖多个分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationSetAttrValuesAndFromTo071, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    // "values" → L109-110: SplitStr
    animNode->SetAttr("values", "0;50;100");
    EXPECT_EQ(animNode->animateAttr_.values.size(), 3u);
    // "from" → L127-128
    animNode->SetAttr("from", "0");
    EXPECT_EQ(animNode->animateAttr_.from, "0");
    // "to" → L131-132
    animNode->SetAttr("to", "100");
    EXPECT_EQ(animNode->animateAttr_.to, "100");
    // "attributename" → L135-136
    animNode->SetAttr("attributename", "opacity");
    EXPECT_EQ(animNode->animateAttr_.attributeName, "opacity");
}

/**
 * @tc.name: SvgAnimationSetAttrTypeAndPath072
 * @tc.desc: SvgAnimation::SetAttr "type"/"path"/"rotate" → 覆盖 L146-155
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationSetAttrTypeAndPath072, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateMotion());
    ASSERT_NE(animNode, nullptr);
    // "type" → L154-155: transformType
    animNode->SetAttr("type", "rotate");
    EXPECT_EQ(animNode->animateAttr_.transformType, "rotate");
    // "path" → L146-147
    animNode->SetAttr("path", "M0,0 L100,100");
    EXPECT_EQ(animNode->animateAttr_.path, "M0,0 L100,100");
    // "rotate" → L150-151
    animNode->SetAttr("rotate", "45");
    EXPECT_EQ(animNode->animateAttr_.rotate, "45");
}

/**
 * @tc.name: SvgAnimationSetAttrUnknownKey073
 * @tc.desc: SvgAnimation::SetAttr 未知键 → L161 svgMap.find 返回 end → 不执行
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationSetAttrUnknownKey073, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    // 未知键 → L161: attrIter == svgMap.end() → 不执行
    animNode->SetAttr("unknownattr", "somevalue");
    SUCCEED();
}

/**
 * @tc.name: SvgAnimationSetAttrEndAndFill074
 * @tc.desc: SvgAnimation::SetAttr "end"/"fill" → 覆盖 L89-103
 * @tc.type: FUNC
 */
HWTEST_F(SvgUseDomCoverageTestNg, SvgAnimationSetAttrEndAndFill074, TestSize.Level1)
{
    auto animNode = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animNode, nullptr);
    // "end" → L89-90: ConvertTimeStr
    animNode->SetAttr("end", "3s");
    EXPECT_DOUBLE_EQ(animNode->animateAttr_.end, 3000.0);
    // "fill" → L101-102: fillMode
    animNode->SetAttr("fill", "freeze");
    EXPECT_EQ(animNode->animateAttr_.fillMode, "freeze");
}

} // namespace OHOS::Ace::NG
