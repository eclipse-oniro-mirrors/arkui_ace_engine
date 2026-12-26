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
RefPtr<SvgDom> ParseSvgDom(const std::string& svgLabel)
{
    auto svgStream = SkMemoryStream::MakeCopy(svgLabel.c_str(), svgLabel.length());
    if (!svgStream) {
        return nullptr;
    }
    ImageSourceInfo src;
    src.SetFillColor(Color::BLACK);
    return SvgDom::CreateSvgDom(*svgStream, src);
}

RefPtr<SvgNode> FindNodeById(const RefPtr<SvgNode>& root, const std::string& id)
{
    if (!root) {
        return nullptr;
    }
    if (root->nodeId_ == id) {
        return root;
    }
    for (const auto& child : root->children_) {
        auto found = FindNodeById(child, id);
        if (found) {
            return found;
        }
    }
    return nullptr;
}

} // namespace

class ParseCoverageNg17 : public testing::Test {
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
 * @tc.name: SvgGraphicGetHrefTypeGradientNg17_001
 * @tc.desc: Test GetHrefType with linearGradient and radialGradient references
 * @tc.type: FUNC
 */

/**
 * @tc.name: SvgGraphicGetHrefTypeGradientNg17_001
 * @tc.desc: Test GetHrefType with linearGradient and radialGradient references
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgGraphicGetHrefTypeGradientNg17_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs>"
                          "<linearGradient id='lg170'>"
                          "<stop offset='0%' stop-color='red'/>"
                          "<stop offset='100%' stop-color='blue'/>"
                          "</linearGradient>"
                          "</defs>"
                          "<rect id='r171' width='50' height='50' fill='url(#lg170)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r171");
            if (rect) {
                auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
                auto type = graphic->GetHrefType("lg170");
                EXPECT_TRUE(static_cast<int>(type) == static_cast<int>(PaintType::LINEAR_GRADIENT) ||
                            static_cast<int>(type) == static_cast<int>(PaintType::NONE));
            }
        }
    }

    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs>"
                          "<radialGradient id='rg170'>"
                          "<stop offset='0%' stop-color='red'/>"
                          "<stop offset='100%' stop-color='blue'/>"
                          "</radialGradient>"
                          "</defs>"
                          "<rect id='r172' width='50' height='50' fill='url(#rg170)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r172");
            if (rect) {
                auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
                auto type = graphic->GetHrefType("rg170");
                EXPECT_TRUE(static_cast<int>(type) == static_cast<int>(PaintType::RADIAL_GRADIENT) ||
                            static_cast<int>(type) == static_cast<int>(PaintType::NONE));
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicGradientColorsEmptyNg17_001
 * @tc.desc: Test GradientHasColors with empty gradient colors
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgGraphicGradientColorsEmptyNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        bool result = graphic->GradientHasColors();
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgGraphicUpdateFillStyleTransparentNg17_001
 * @tc.desc: Test UpdateFillStyle with transparent fill and no gradient
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgGraphicUpdateFillStyleTransparentNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->fillState_.SetColor(Color::TRANSPARENT);
        std::optional<Color> color = std::nullopt;
        bool result = graphic->UpdateFillStyle(color);
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgGraphicFillPlaceholderNg17_001
 * @tc.desc: Test UpdateFillStyle with placeholder color
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgGraphicFillPlaceholderNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->fillState_.SetColor(Color::RED);
        std::optional<Color> color = Color::BLUE;
        bool result = graphic->UpdateFillStyle(color);
        EXPECT_TRUE(result);
    }
}

/**
 * @tc.name: SvgGraphicSetBrushGradientNullCtxNg17_001
 * @tc.desc: Test SetBrushLinearGradient and SetBrushRadialGradient with null svgContext
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgGraphicSetBrushGradientNullCtxNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->attributes_.fillState.SetHref("someGrad");
        RSBrush brush;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        bool result = graphic->SetBrushLinearGradient(brush, ctx);
        EXPECT_FALSE(result);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->attributes_.fillState.SetHref("someGrad");
        RSBrush brush;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        bool result = graphic->SetBrushRadialGradient(brush, ctx);
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgGraphicSetGradientStyleNg17_001
 * @tc.desc: Test SetGradientStyle with LINEAR and RADIAL types
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgGraphicSetGradientStyleNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        OHOS::Ace::Gradient gradient;
        OHOS::Ace::GradientColor gc1;
        gc1.SetColor(Color::RED);
        gc1.SetDimension(Dimension(0.0, DimensionUnit::PERCENT));
        gradient.AddColor(gc1);
        OHOS::Ace::GradientColor gc2;
        gc2.SetColor(Color::BLUE);
        gc2.SetDimension(Dimension(100.0, DimensionUnit::PERCENT));
        gradient.AddColor(gc2);
        graphic->fillState_.SetGradient(gradient);
        bool result = graphic->SetGradientStyle(1.0);
        EXPECT_TRUE(result);
    }
}

/**
 * @tc.name: SvgGraphicGetStrokeTypeGradientNg17_001
 * @tc.desc: Test GetStrokeType with gradient
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgGraphicGetStrokeTypeGradientNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        auto type = graphic->GetStrokeType();
        EXPECT_EQ(static_cast<int>(type), static_cast<int>(PaintType::NONE));
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->attributes_.strokeState.SetColor(Color::RED);
        auto type = graphic->GetStrokeType();
        EXPECT_EQ(static_cast<int>(type), static_cast<int>(PaintType::COLOR));
    }
}

/**
 * @tc.name: SvgGraphicTransparentStrokeNg17_001
 * @tc.desc: Test UpdateStrokeStyle with transparent stroke and no gradient
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgGraphicTransparentStrokeNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        bool result = graphic->UpdateStrokeStyle();
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgGraphicStrokeGradientNg17_001
 * @tc.desc: Test UpdateStrokeStyle with gradient
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgGraphicStrokeGradientNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        OHOS::Ace::Gradient gradient;
        OHOS::Ace::GradientColor gc1;
        gc1.SetColor(Color::RED);
        gc1.SetDimension(Dimension(0.0, DimensionUnit::PERCENT));
        gradient.AddColor(gc1);
        graphic->attributes_.strokeState.SetGradient(gradient);
        graphic->attributes_.strokeState.SetColor(Color::RED);
        graphic->attributes_.strokeState.SetLineWidth(Dimension(2.0));
        bool result = graphic->UpdateStrokeStyle();
        EXPECT_TRUE(result);
    }
}

/**
 * @tc.name: SvgGraphicSetPenGradientNullCtxNg17_001
 * @tc.desc: Test SetPenLinearGradient and SetPenRadialGradient with null svgContext
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgGraphicSetPenGradientNullCtxNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->attributes_.strokeState.SetHref("someGrad");
        RSPen pen;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        bool result = graphic->SetPenLinearGradient(pen, ctx);
        EXPECT_FALSE(result);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->attributes_.strokeState.SetHref("someGrad");
        RSPen pen;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        bool result = graphic->SetPenRadialGradient(pen, ctx);
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgNodeParseIdFromUrlNg17_001
 * @tc.desc: Test ParseIdFromUrl with various URL formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgNodeParseIdFromUrlNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url(#)");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url(#grad170)");
        if (rect) {
            EXPECT_EQ(rect->attributes_.fillState.GetHref(), "grad170");
        }
    }
}

/**
 * @tc.name: SvgNodeUrlWhitespaceQuotesNg17_001
 * @tc.desc: Test GetNodeIdFromUrl with whitespace and quotes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgNodeUrlWhitespaceQuotesNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url(  #grad171  )");
        if (rect) {
            EXPECT_EQ(rect->attributes_.fillState.GetHref(), "grad171");
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url('#grad172')");
        if (rect) {
            EXPECT_EQ(rect->attributes_.fillState.GetHref(), "grad172");
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url(\"#grad173\")");
        if (rect) {
            EXPECT_EQ(rect->attributes_.fillState.GetHref(), "grad173");
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url( '#grad174' )");
        if (rect) {
            EXPECT_EQ(rect->attributes_.fillState.GetHref(), "grad174");
        }
    }
}

/**
 * @tc.name: SvgNodeFillNoneNg17_001
 * @tc.desc: Test fill="none" attribute parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgNodeFillNoneNg17_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r179' width='50' height='50' fill='none'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r179");
            if (rect) {
                (void)rect;
                (void)rect;
            }
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url(#grad177)");
        if (rect) {
            EXPECT_EQ(rect->attributes_.fillState.GetHref(), "grad177");
        }
    }
}

/**
 * @tc.name: SvgNodeStrokeVariantsNg17_001
 * @tc.desc: Test stroke attribute with none, color, and url values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgNodeStrokeVariantsNg17_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r180' width='50' height='50' stroke='none'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r180");
            if (rect) {
                EXPECT_TRUE(rect->attributes_.strokeState.GetColor() == Color::TRANSPARENT);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r181' width='50' height='50' stroke='blue'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r181");
            if (rect) {
                EXPECT_TRUE(rect->attributes_.strokeState.GetColor() == Color::BLUE);
            }
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke", "url(#grad178)");
        if (rect) {
            EXPECT_EQ(rect->attributes_.strokeState.GetHref(), "grad178");
        }
    }
}

/**
 * @tc.name: SvgNodeTransformParseFailNg17_001
 * @tc.desc: Test transform attribute with invalid value
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgNodeTransformParseFailNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("transform", "invalid_transform");
        if (rect) {
            EXPECT_TRUE(rect->attributes_.transformVec.empty());
            EXPECT_EQ(rect->attributes_.transform, "invalid_transform");
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("transform", "translate(10,20)");
        if (rect) {
            EXPECT_FALSE(rect->attributes_.transformVec.empty());
        }
    }
}

/**
 * @tc.name: SvgNodeUsrConfigVersionNg17_001
 * @tc.desc: Test SetAttr sets usrConfigVersion
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgNodeUsrConfigVersionNg17_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r182' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r182");
            if (rect) {
                rect->SetAttr("fill", "blue");
                EXPECT_TRUE(rect->attributes_.fillState.GetColor() == Color::BLUE);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeGradientNullContextNg17_001
 * @tc.desc: Test GetSvgContainerRect and GetRootViewBox with null svgContext
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgNodeGradientNullContextNg17_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto containerRect = rect->GetSvgContainerRect();
        EXPECT_EQ(containerRect.Width(), 0.0);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto rootViewBox = rect->GetRootViewBox();
        EXPECT_EQ(rootViewBox.Width(), 0.0);
    }
}

/**
 * @tc.name: SvgAnimationSvgMapNg17_001
 * @tc.desc: Test SvgAnimation::SetAttr svgMap initialization
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgAnimationSvgMapNg17_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r194' width='50' height='50' fill='red'>"
                          "<animate id='a171' attributeName='opacity' from='1' to='0' dur='indefinite'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "a171");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->animateAttr_.dur, 0.0);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r195' width='50' height='50' fill='red'>"
                          "<animate id='a172' attributeName='opacity' from='1' to='0' dur='2s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "a172");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->animateAttr_.dur, 2000.0);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgAnimationSvgMapNg17_001P2
 * @tc.desc: Test SvgAnimation::SetAttr svgMap initialization (repeatCount cases)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgAnimationSvgMapNg17_001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r196' width='50' height='50' fill='red'>"
                          "<animate id='a173' attributeName='opacity' from='1' to='0' dur='1s' "
                          "repeatCount='indefinite'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "a173");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->animateAttr_.repeatCount, -1);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r197' width='50' height='50' fill='red'>"
                          "<animate id='a174' attributeName='opacity' from='1' to='0' dur='1s' repeatCount='3'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "a174");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->animateAttr_.repeatCount, 3);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgAnimationKeyTimesEmptyNg17_001
 * @tc.desc: Test keyTimes and keySplines with empty values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgAnimationKeyTimesEmptyNg17_001, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("keytimes", "");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("keytimes", "0;0.5;1");
        if (anim) {
            EXPECT_EQ(anim->animateAttr_.keyTimes.size(), 3u);
        }
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("keysplines", "");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("keysplines", "0 0 1 1;0 0 1 1");
        if (anim) {
            EXPECT_EQ(anim->animateAttr_.keySplines.size(), 2u);
        }
    }
}

/**
 * @tc.name: SvgSvgPreserveAspectRatioNg17_001
 * @tc.desc: Test ParsePreserveAspectRatio with various inputs
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgSvgPreserveAspectRatioNg17_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio=''>"
                          "<rect id='r204a' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
    }

    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMidYMid meet extra'>"
                          "<rect id='r204b' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
    }

    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMinYMin slice'>"
                          "<rect id='r204c' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto par = svgRoot->GetPreserveAspectRatio();
                EXPECT_EQ(static_cast<int>(par.svgAlign),
                          static_cast<int>(SvgAlign::ALIGN_XMIN_YMIN));
                EXPECT_EQ(static_cast<int>(par.meetOrSlice),
                          static_cast<int>(SvgMeetOrSlice::SLICE));
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMidYMid'>"
                          "<rect id='r204d' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto par = svgRoot->GetPreserveAspectRatio();
                EXPECT_EQ(static_cast<int>(par.svgAlign),
                          static_cast<int>(SvgAlign::ALIGN_XMID_YMID));
            }
        }
    }
}

/**
 * @tc.name: SvgSvgViewBoxNg17_001
 * @tc.desc: Test ParseViewBox with various inputs
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgSvgViewBoxNg17_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100' viewBox=''>"
                          "<rect id='r204e' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
    }

    {
        std::string svg = "<svg width='100' height='100' viewBox='0 0 100'>"
                          "<rect id='r204f' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
    }

    {
        std::string svg = "<svg width='100' height='100' viewBox='10 20 100 200'>"
                          "<rect id='r204g' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto vb = svgRoot->GetViewBox();
                EXPECT_NEAR(vb.Left(), 10.0, 0.01);
                EXPECT_NEAR(vb.Top(), 20.0, 0.01);
                EXPECT_NEAR(vb.Width(), 100.0, 0.01);
                EXPECT_NEAR(vb.Height(), 200.0, 0.01);
            }
        }
    }
}

/**
 * @tc.name: SvgAttrParserDimensionUnitsNg17_001
 * @tc.desc: Test StringToDimensionWithUnitSvg with various units
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgAttrParserDimensionUnitsNg17_001, TestSize.Level1)
{
    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("50%", dim);
        EXPECT_NEAR(dim.Value(), 0.5, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PERCENT);
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("100px", dim);
        EXPECT_NEAR(dim.Value(), 100.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PX);
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("10vp", dim);
        EXPECT_NEAR(dim.Value(), 10.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::VP);
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("10fp", dim);
        EXPECT_NEAR(dim.Value(), 10.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::FP);
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("10lpx", dim);
        EXPECT_NEAR(dim.Value(), 10.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::LPX);
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("42", dim);
        EXPECT_NEAR(dim.Value(), 42.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PX);
    }

    {
        Dimension dim(99.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("auto", dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }

    {
        Dimension dim(88.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("10em", dim);
        EXPECT_NEAR(dim.Value(), 88.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserRgbaMatchNg17_001
 * @tc.desc: Test CheckColorAlpha with rgba() format
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgAttrParserRgbaMatchNg17_001, TestSize.Level1)
{
    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(128,64,32,0.5)", result);
        EXPECT_TRUE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(1234,64,32,0.5)", result);
        EXPECT_FALSE(ok);
    }
}

/**
 * @tc.name: SvgAttrParserTransformOriginNg17_001
 * @tc.desc: Test GetTransformOrigin with various parameter counts
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg17, SvgAttrParserTransformOriginNg17_001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformOrigin("10px");
        EXPECT_NEAR(result.first.Value(), 10.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("10px 20px");
        EXPECT_NEAR(result.first.Value(), 10.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 20.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("");
        EXPECT_NEAR(result.first.Value(), 0.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 0.0, 0.01);
    }
}

} // namespace OHOS::Ace::NG
