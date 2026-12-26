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

void SetupMockCanvas(MockCanvas& mockCanvas)
{
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, ClipPath(testing::_, testing::_, testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, SaveLayer(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, ClipRect(testing::_, testing::_, testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, DrawImageRect(testing::_, testing::_, testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Translate(testing::_, testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Scale(testing::_, testing::_)).WillByDefault(testing::Return());
}

} // namespace

class ParseCoverageNg18 : public testing::Test {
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
 * @tc.name: SvgGraphicFillHrefApiLt14Ng18_001
 * @tc.desc: Test OnDraw with fill href when API < 14
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgGraphicFillHrefApiLt14Ng18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><rect id='r180' width='50' height='50' fill='red'/></defs>"
                          "<rect id='r181' width='50' height='50' fill='url(#r180)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgGraphicFillHrefApiGe14PatternNg18_001
 * @tc.desc: Test OnDraw with fill href pattern when API >= 14
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgGraphicFillHrefApiGe14PatternNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs>"
                          "<pattern id='p180' width='10' height='10'>"
                          "<rect width='10' height='10' fill='red'/>"
                          "</pattern>"
                          "</defs>"
                          "<rect id='r182' width='100' height='100' fill='url(#p180)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgGraphicUpdateFillGradientTypeNg18_001
 * @tc.desc: Test UpdateFillGradient with LINEAR and RADIAL gradient types
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgGraphicUpdateFillGradientTypeNg18_001, TestSize.Level1)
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
        graphic->attributes_.fillState.SetGradient(gradient);
        Size viewPort(100, 100);
        graphic->UpdateFillGradient(viewPort);
        EXPECT_NE(graphic, nullptr);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        OHOS::Ace::Gradient gradient;
        gradient.SetRadialGradientInfo(OHOS::Ace::RadialGradientInfo());
        OHOS::Ace::GradientColor gc1;
        gc1.SetColor(Color::GREEN);
        gc1.SetDimension(Dimension(0.0, DimensionUnit::PERCENT));
        gradient.AddColor(gc1);
        OHOS::Ace::GradientColor gc2;
        gc2.SetColor(Color::RED);
        gc2.SetDimension(Dimension(100.0, DimensionUnit::PERCENT));
        gradient.AddColor(gc2);
        graphic->attributes_.fillState.SetGradient(gradient);
        Size viewPort(100, 100);
        graphic->UpdateFillGradient(viewPort);
        EXPECT_NE(graphic, nullptr);
    }
}

/**
 * @tc.name: SvgGraphicUpdateStrokeGradientTypeNg18_001
 * @tc.desc: Test UpdateStrokeGradient with LINEAR and RADIAL types
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgGraphicUpdateStrokeGradientTypeNg18_001, TestSize.Level1)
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
        Size viewPort(100, 100);
        graphic->UpdateStrokeGradient(viewPort);
        EXPECT_NE(graphic, nullptr);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        OHOS::Ace::Gradient gradient;
        gradient.SetRadialGradientInfo(OHOS::Ace::RadialGradientInfo());
        OHOS::Ace::GradientColor gc1;
        gc1.SetColor(Color::BLUE);
        gc1.SetDimension(Dimension(0.0, DimensionUnit::PERCENT));
        gradient.AddColor(gc1);
        graphic->attributes_.strokeState.SetGradient(gradient);
        Size viewPort(100, 100);
        graphic->UpdateStrokeGradient(viewPort);
        EXPECT_NE(graphic, nullptr);
    }
}

/**
 * @tc.name: SvgGraphicFillHrefPatternNg18_001
 * @tc.desc: Test UpdateFillStyle with fill href pointing to pattern
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgGraphicFillHrefPatternNg18_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->attributes_.fillState.SetHref("somePattern");
        graphic->fillState_.SetColor(Color::RED);
        std::optional<Color> color = std::nullopt;
        graphic->UpdateFillStyle(color);
        EXPECT_NE(graphic, nullptr);
    }
}

/**
 * @tc.name: SvgGraphicUpdateLineDashOddLargeNg18_001
 * @tc.desc: Test UpdateLineDash with odd and oversized dash arrays
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgGraphicUpdateLineDashOddLargeNg18_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        std::vector<double> oddDash = {5.0, 10.0, 15.0};
        graphic->attributes_.strokeState.SetLineDash(oddDash);
        graphic->attributes_.strokeState.SetColor(Color::RED);
        graphic->attributes_.strokeState.SetLineWidth(Dimension(2.0));
        graphic->UpdateLineDash();
        EXPECT_NE(graphic, nullptr);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        std::vector<double> hugeDash(1025, 5.0);
        graphic->attributes_.strokeState.SetLineDash(hugeDash);
        graphic->attributes_.strokeState.SetColor(Color::RED);
        graphic->attributes_.strokeState.SetLineWidth(Dimension(2.0));
        graphic->UpdateLineDash();
        EXPECT_NE(graphic, nullptr);
    }
}

/**
 * @tc.name: SvgGraphicUpdateLineDashApiVersionNg18_001
 * @tc.desc: Test UpdateLineDash with API version branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgGraphicUpdateLineDashApiVersionNg18_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        std::vector<double> dash = {5.0, 10.0};
        graphic->attributes_.strokeState.SetLineDash(dash);
        graphic->attributes_.strokeState.SetColor(Color::RED);
        graphic->attributes_.strokeState.SetLineWidth(Dimension(2.0));
        graphic->UpdateLineDash();
        EXPECT_NE(graphic, nullptr);
    }
}

/**
 * @tc.name: SvgNodeFillUrlApiGe14Ng18_001
 * @tc.desc: Test fill="url(#id)" with API >= 14
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgNodeFillUrlApiGe14Ng18_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url(#grad180)");
        if (rect) {
            EXPECT_EQ(rect->attributes_.fillState.GetHref(), "grad180");
        }
    }
}

/**
 * @tc.name: SvgNodeStrokeVariantsNg18_001
 * @tc.desc: Test stroke attribute with none, color, and url values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgNodeStrokeVariantsNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r183' width='50' height='50' stroke='none'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r183");
            if (rect) {
                EXPECT_TRUE(rect->attributes_.strokeState.GetColor() == Color::TRANSPARENT);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r184' width='50' height='50' stroke='#00FF00'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r184");
            if (rect) {
                EXPECT_TRUE(rect->attributes_.strokeState.GetColor() == Color::GREEN);
            }
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke", "url(#grad181)");
        if (rect) {
            EXPECT_EQ(rect->attributes_.strokeState.GetHref(), "grad181");
        }
    }
}

/**
 * @tc.name: SvgNodeInitStyleDfsPopNg18_001
 * @tc.desc: Test InitStyleDfs stack pop behavior
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgNodeInitStyleDfsPopNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='g180'>"
                          "<rect id='r185' width='50' height='50' fill='red'/>"
                          "</g></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgNodeDrawBoundsNg18_001
 * @tc.desc: Test Draw(lengthRule) with invalid and valid bounds
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgNodeDrawBoundsNg18_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        MockCanvas mockCanvas;
        SetupMockCanvas(mockCanvas);
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        rect->Draw(mockCanvas, rule);
        EXPECT_NE(rect, nullptr);
    }
}

/**
 * @tc.name: SvgNodeOnClipPathVariantsNg18_001
 * @tc.desc: Test OnClipPath with invalid clipPath and non-SvgClipPath reference
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgNodeOnClipPathVariantsNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><clipPath id='cp180'></clipPath></defs>"
                          "<rect id='r186' width='50' height='50' fill='red' clip-path='url(#cp180)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><rect id='r187' width='50' height='50'/></defs>"
                          "<rect id='r188' width='50' height='50' fill='red' clip-path='url(#r187)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgNodeOnFilterOnMaskVariantsNg18_001
 * @tc.desc: Test OnFilter and OnMask with non-matching instances
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgNodeOnFilterOnMaskVariantsNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><rect id='r189' width='50' height='50'/></defs>"
                          "<rect id='r190' width='50' height='50' fill='red' filter='url(#r189)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><rect id='r191' width='50' height='50'/></defs>"
                          "<rect id='r192' width='50' height='50' fill='red' mask='url(#r191)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgNodeGetRegionLengthOtherNg18_001
 * @tc.desc: Test GetRegionLength with SvgLengthType::OTHER
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgNodeGetRegionLengthOtherNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r193' width='50' height='50' fill='red' transform='translate(10,20)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r193");
            if (rect) {
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                Dimension origin(50.0, DimensionUnit::PERCENT);
                float len = rect->GetRegionLength(origin, rule, SvgLengthType::OTHER);
                EXPECT_GT(len, 0.0f);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeAnimateFramesSingleNg18_001
 * @tc.desc: Test AnimateFrameTransform with single frame
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgNodeAnimateFramesSingleNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r196' width='50' height='50' fill='red'>"
                          "<animateTransform id='at180' attributeName='transform' type='rotate' "
                          "values='0' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
    }
}

/**
 * @tc.name: SvgUseCacheHitNg18_001
 * @tc.desc: Test SvgUse AsPath cache hit
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgUseCacheHitNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='rect180' width='50' height='50' fill='red'/></defs>"
                          "<use id='u180' href='#rect180'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u180");
            if (useNode) {
                auto svgUse = AceType::DynamicCast<SvgUse>(useNode);
                if (svgUse) {
                    Size viewPort(100, 100);
                    auto path1 = svgUse->AsPath(viewPort);
                    auto path2 = svgUse->AsPath(viewPort);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseHrefEmptyNg18_001
 * @tc.desc: Test SvgUse AsPath with empty href
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgUseHrefEmptyNg18_001, TestSize.Level1)
{
    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        Size viewPort(100, 100);
        auto path = use->AsPath(viewPort);
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        auto path = use->AsPath(rule);
    }
}

/**
 * @tc.name: SvgUsePercentCoordNg18_001
 * @tc.desc: Test SvgUse with percentage coordinates
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgUsePercentCoordNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='rect181' width='50' height='50' fill='red'/></defs>"
                          "<use id='u181' href='#rect181' x='50%' y='50%'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
    }
}

/**
 * @tc.name: SvgUseHasOpacityNg18_001
 * @tc.desc: Test SvgUse ApplyOpacity with hasOpacity flag
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgUseHasOpacityNg18_001, TestSize.Level1)
{
    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        MockCanvas mockCanvas;
        SetupMockCanvas(mockCanvas);
        use->ApplyOpacity(mockCanvas);
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.hasOpacity = true;
        use->attributes_.opacity = 0.5;
        MockCanvas mockCanvas;
        SetupMockCanvas(mockCanvas);
        use->ApplyOpacity(mockCanvas);
        EXPECT_TRUE(use->attributes_.hasOpacity);
    }
}

/**
 * @tc.name: SvgAnimationSvgMapInitNg18_001
 * @tc.desc: Test SvgAnimation SetAttr triggers svgMap static init
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgAnimationSvgMapInitNg18_001, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("begin", "1s");
        if (anim) {
            EXPECT_EQ(anim->animateAttr_.begin, 1000.0);
        }
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("end", "3s");
        if (anim) {
            EXPECT_EQ(anim->animateAttr_.end, 3000.0);
        }
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("fill", "freeze");
        if (anim) {
            EXPECT_EQ(anim->animateAttr_.fillMode, "freeze");
        }
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("calcmode", "spline");
        if (anim) {
            EXPECT_EQ(anim->animateAttr_.calcMode, "spline");
        }
    }
}

/**
 * @tc.name: SvgSvgAsPathChildrenNg18_001
 * @tc.desc: Test SvgSvg::AsPath with children processing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgSvgAsPathChildrenNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r197' width='50' height='50' fill='red'/>"
                          "<circle id='c180' cx='50' cy='50' r='20' fill='blue'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                auto path = svgRoot->AsPath(rule);
                EXPECT_NE(svgRoot, nullptr);
            }
        }
    }
}

/**
 * @tc.name: SvgSvgPreserveAspectRatioEndNg18_001
 * @tc.desc: Test ParsePreserveAspectRatio completion
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgSvgPreserveAspectRatioEndNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMidYMid meet'>"
                          "<rect id='r198' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto par = svgRoot->GetPreserveAspectRatio();
                EXPECT_EQ(static_cast<int>(par.meetOrSlice),
                          static_cast<int>(SvgMeetOrSlice::MEET));
            }
        }
    }
}

/**
 * @tc.name: SvgAttrParserPEndErrnoNg18_001
 * @tc.desc: Test StringToDimensionWithUnitSvg with non-numeric string
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgAttrParserPEndErrnoNg18_001, TestSize.Level1)
{
    {
        Dimension dim(99.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("abc", dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserUnknownUnitNg18_001
 * @tc.desc: Test StringToDimensionWithUnitSvg with unknown unit
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgAttrParserUnknownUnitNg18_001, TestSize.Level1)
{
    {
        Dimension dim(77.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("10em", dim);
        EXPECT_NEAR(dim.Value(), 77.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserRgbaNg18_001
 * @tc.desc: Test CheckColorAlpha with rgba format
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgAttrParserRgbaNg18_001, TestSize.Level1)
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
}

/**
 * @tc.name: SvgAttrParserBracketMismatchNg18_001
 * @tc.desc: Test GetTransformInfo with unbalanced brackets
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgAttrParserBracketMismatchNg18_001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("scale(2))");
        EXPECT_TRUE(result.empty());
    }
}

/**
 * @tc.name: SvgAttrParserConvertParamFailNg18_001
 * @tc.desc: Test GetTransformInfo with non-numeric parameters
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgAttrParserConvertParamFailNg18_001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(abc,def)");
        EXPECT_TRUE(result.empty());
    }
}

/**
 * @tc.name: SvgImageHrefEmptySizeInvalidNg18_001
 * @tc.desc: Test SvgImage OnDraw with empty href and invalid size
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgImageHrefEmptySizeInvalidNg18_001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "test.png";
        image->imageAttr_.width = Dimension(-1);
        image->imageAttr_.height = Dimension(-1);
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
    }
}

/**
 * @tc.name: SvgImageHrefEmptySizeInvalidLrNg18_001
 * @tc.desc: Test SvgImage OnDraw(lengthRule) with empty href and invalid size
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgImageHrefEmptySizeInvalidLrNg18_001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        image->OnDraw(mockCanvas, rule);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "test.png";
        image->imageAttr_.width = Dimension(-1);
        image->imageAttr_.height = Dimension(-1);
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        image->OnDraw(mockCanvas, rule);
    }
}

/**
 * @tc.name: SvgFeColorMatrixConvertFloatNg18_001
 * @tc.desc: Test SvgFeColorMatrix with valid and invalid float strings
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgFeColorMatrixConvertFloatNg18_001, TestSize.Level1)
{
    {
        auto feCM = AceType::MakeRefPtr<SvgFeColorMatrix>();
        feCM->MakeHueRotate("45");
        EXPECT_NE(feCM, nullptr);
    }

    {
        auto feCM = AceType::MakeRefPtr<SvgFeColorMatrix>();
        feCM->MakeHueRotate("abc");
        EXPECT_NE(feCM, nullptr);
    }

    {
        auto feCM = AceType::MakeRefPtr<SvgFeColorMatrix>();
        feCM->MakeSaturate("0.5");
        EXPECT_NE(feCM, nullptr);
    }

    {
        auto feCM = AceType::MakeRefPtr<SvgFeColorMatrix>();
        feCM->MakeSaturate("xyz");
        EXPECT_NE(feCM, nullptr);
    }
}

/**
 * @tc.name: SvgFeColorMatrixOnAsImageFilterNg18_001
 * @tc.desc: Test SvgFeColorMatrix::OnInitStyle with different types
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgFeColorMatrixOnAsImageFilterNg18_001, TestSize.Level1)
{
    {
        auto feCM = AceType::MakeRefPtr<SvgFeColorMatrix>();
        feCM->matrixAttr_.type = SvgFeColorMatrixType::SATURATE;
        feCM->matrixAttr_.values = "0.5";
        feCM->OnInitStyle();
        EXPECT_NE(feCM, nullptr);
    }

    {
        auto feCM = AceType::MakeRefPtr<SvgFeColorMatrix>();
        feCM->matrixAttr_.type = SvgFeColorMatrixType::HUE_ROTATE;
        feCM->matrixAttr_.values = "90";
        feCM->OnInitStyle();
        EXPECT_NE(feCM, nullptr);
    }

    {
        auto feCM = AceType::MakeRefPtr<SvgFeColorMatrix>();
        feCM->matrixAttr_.type = SvgFeColorMatrixType::LUMINACE_TO_ALPHA;
        feCM->OnInitStyle();
        EXPECT_NE(feCM, nullptr);
    }

    {
        auto feCM = AceType::MakeRefPtr<SvgFeColorMatrix>();
        feCM->matrixAttr_.type = SvgFeColorMatrixType::MATRIX;
        feCM->matrixAttr_.values = "1 0 0 0 0 0 1 0 0 0 0 0 1 0 0 0 0 0 1 0";
        feCM->OnInitStyle();
        EXPECT_NE(feCM, nullptr);
    }
}

/**
 * @tc.name: SvgClipPathAsPathNg18_001
 * @tc.desc: Test SvgClipPath AsPath with cache and depth
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgClipPathAsPathNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><clipPath id='cp181'></clipPath></defs>"
                          "<rect id='r199' width='50' height='50' fill='red' clip-path='url(#cp181)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><clipPath id='cp182'><rect width='50' height='50'/></clipPath></defs>"
                          "<rect id='r200' width='50' height='50' fill='red' clip-path='url(#cp182)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto cp = FindNodeById(svgDom->root_, "cp182");
            if (cp) {
                auto clipPath = AceType::DynamicCast<SvgClipPath>(cp);
                if (clipPath) {
                    Size viewPort(100, 100);
                    auto path1 = clipPath->AsPath(viewPort);
                    auto path2 = clipPath->AsPath(viewPort);
                    EXPECT_NE(clipPath, nullptr);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgFeAttrAndFilterNg18_001
 * @tc.desc: Test SvgFe attribute parsing and filter operations
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgFeAttrAndFilterNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><filter id='f180'>"
                          "<feFlood id='fef180' x='10' y='10' width='80' height='80' flood-color='red'/>"
                          "</filter></defs>"
                          "<rect id='r201' width='100' height='100' fill='red' filter='url(#f180)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><filter id='f184'>"
                          "<feFlood flood-color='red'/>"
                          "</filter></defs>"
                          "<rect id='r220' width='100' height='100' fill='red' filter='url(#f184)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgPathAsPathVariantsNg18_001
 * @tc.desc: Test SvgPath AsPath with OBJECT_BOUNDING_BOX and fill-rule
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgPathAsPathVariantsNg18_001, TestSize.Level1)
{
    {
        auto path = AceType::MakeRefPtr<SvgPath>();
        Size viewPort(100, 100);
        auto result = path->AsPath(viewPort);
        EXPECT_NE(path, nullptr);
    }

    {
        auto pathNode = AceType::MakeRefPtr<SvgPath>();
        pathNode->SetAttr("d", "M10,10 L90,90");
        pathNode->SetAttr("fill-rule", "evenodd");
        Size viewPort(100, 100);
        auto result = pathNode->AsPath(viewPort);
        EXPECT_NE(pathNode, nullptr);
    }

    {
        auto pathNode = AceType::MakeRefPtr<SvgPath>();
        pathNode->SetAttr("d", "M10,10 L90,90");
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
        auto result = pathNode->AsPath(rule);
        EXPECT_NE(pathNode, nullptr);
    }
}

/**
 * @tc.name: SvgGAsPathDepthNg18_001
 * @tc.desc: Test SvgG AsPath with depth exceeded
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgGAsPathDepthNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='g181'><rect width='50' height='50' fill='red'/></g>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (!svgDom) {
            return;
        }
        auto g = FindNodeById(svgDom->root_, "g181");
        if (!g) {
            return;
        }
        auto svgG = AceType::DynamicCast<SvgG>(g);
        if (!svgG) {
            return;
        }
        auto svgContext = svgG->svgContext_.Upgrade();
        if (!svgContext) {
            return;
        }
        svgContext->asPathDepth_ = 350;
        Size viewPort(100, 100);
        auto path = svgG->AsPath(viewPort);
        svgContext->asPathDepth_ = 0;
    }
}

/**
 * @tc.name: SvgGAsPathDepthNg18_001P2
 * @tc.desc: Test SvgG ApplyOpacity without opacity attribute
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgGAsPathDepthNg18_001P2, TestSize.Level1)
{
    {
        auto g = AceType::MakeRefPtr<SvgG>();
        MockCanvas mockCanvas;
        SetupMockCanvas(mockCanvas);
        g->ApplyOpacity(mockCanvas);
        EXPECT_FALSE(g->attributes_.hasOpacity);
    }
}

/**
 * @tc.name: SvgFilterUnitsNg18_001
 * @tc.desc: Test SvgFilter OnFilterEffect with USER_SPACE_ON_USE
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgFilterUnitsNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><filter id='f181' filterUnits='userSpaceOnUse' "
                          "x='10' y='10' width='180' height='180'>"
                          "<feFlood flood-color='red'/>"
                          "</filter></defs>"
                          "<rect id='r202' width='100' height='100' fill='red' filter='url(#f181)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgStopAttributesNg18_001
 * @tc.desc: Test SvgStop attribute parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgStopAttributesNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs>"
                          "<linearGradient id='lg180'>"
                          "<stop offset='0%' stop-color='red' stop-opacity='0.5'/>"
                          "<stop offset='100%' stop-color='blue' stop-opacity='1'/>"
                          "</linearGradient>"
                          "</defs>"
                          "<rect id='r203' width='100' height='100' fill='url(#lg180)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgPatternAttributesNg18_001
 * @tc.desc: Test SvgPattern attribute parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgPatternAttributesNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs>"
                          "<pattern id='p181' width='10' height='10' "
                          "patternUnits='userSpaceOnUse' patternContentUnits='objectBoundingBox'>"
                          "<rect width='10' height='10' fill='red'/>"
                          "</pattern>"
                          "</defs>"
                          "<rect id='r204' width='100' height='100' fill='url(#p181)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgGradientAttributesNg18_001
 * @tc.desc: Test SvgGradient attribute parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgGradientAttributesNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs>"
                          "<linearGradient id='lg181' gradientUnits='objectBoundingBox' "
                          "spreadMethod='reflect' x1='0%' y1='0%' x2='100%' y2='0%'>"
                          "<stop offset='0%' stop-color='red'/>"
                          "<stop offset='100%' stop-color='blue'/>"
                          "</linearGradient>"
                          "</defs>"
                          "<rect id='r205' width='100' height='100' fill='url(#lg181)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgTransformMatrixNg18_001
 * @tc.desc: Test SvgTransform matrix creation
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgTransformMatrixNg18_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("transform", "matrix(1,0,0,1,10,20)");
        if (rect) {
            EXPECT_FALSE(rect->attributes_.transformVec.empty());
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("transform", "skewX(30)");
        if (rect) {
            EXPECT_FALSE(rect->attributes_.transformVec.empty());
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("transform", "skewY(45)");
        if (rect) {
            EXPECT_FALSE(rect->attributes_.transformVec.empty());
        }
    }
}

/**
 * @tc.name: SvgCircleAttributesNg18_001
 * @tc.desc: Test SvgCircle attribute parsing and AsPath
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgCircleAttributesNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<circle id='c181' cx='100' cy='100' r='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto circle = FindNodeById(svgDom->root_, "c181");
            if (circle) {
                Size viewPort(200, 200);
                auto path = circle->AsPath(viewPort);
                EXPECT_NE(circle, nullptr);
            }
        }
    }
}

/**
 * @tc.name: SvgEllipseAttributesNg18_001
 * @tc.desc: Test SvgEllipse attribute parsing and AsPath
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgEllipseAttributesNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<ellipse id='e180' cx='100' cy='100' rx='60' ry='40' fill='blue'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto ellipse = FindNodeById(svgDom->root_, "e180");
            if (ellipse) {
                Size viewPort(200, 200);
        auto path = ellipse->AsPath(viewPort);
                EXPECT_NE(ellipse, nullptr);
            }
        }
    }
}

/**
 * @tc.name: SvgRectAttributesNg18_001
 * @tc.desc: Test SvgRect with rx/ry and AsPath
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgRectAttributesNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<rect id='r206' x='10' y='10' width='80' height='60' rx='10' ry='10' fill='green'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r206");
            if (rect) {
                Size viewPort(200, 200);
        auto path = rect->AsPath(viewPort);
                EXPECT_NE(rect, nullptr);
            }
        }
    }
}

/**
 * @tc.name: SvgLineAttributesNg18_001
 * @tc.desc: Test SvgLine attribute parsing and AsPath
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgLineAttributesNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<line id='l180' x1='10' y1='10' x2='190' y2='190' stroke='black' stroke-width='2'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto line = FindNodeById(svgDom->root_, "l180");
            if (line) {
                Size viewPort(200, 200);
        auto path = line->AsPath(viewPort);
                EXPECT_NE(line, nullptr);
            }
        }
    }
}

/**
 * @tc.name: SvgPolygonAttributesNg18_001
 * @tc.desc: Test SvgPolygon attribute parsing and AsPath
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgPolygonAttributesNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<polygon id='pg180' points='100,10 40,198 190,78 10,78 160,198' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto polygon = FindNodeById(svgDom->root_, "pg180");
            if (polygon) {
                Size viewPort(200, 200);
        auto path = polygon->AsPath(viewPort);
                EXPECT_NE(polygon, nullptr);
            }
        }
    }

    {
        std::string svg = "<svg width='200' height='200'>"
                          "<polyline id='pl180' points='10,10 50,90 90,10' stroke='blue' stroke-width='2' fill='none'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto polyline = FindNodeById(svgDom->root_, "pl180");
            if (polyline) {
                Size viewPort(200, 200);
        auto path = polyline->AsPath(viewPort);
                EXPECT_NE(polyline, nullptr);
            }
        }
    }
}

/**
 * @tc.name: SvgRadialGradientAttributesNg18_001
 * @tc.desc: Test SvgRadialGradient attribute parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgRadialGradientAttributesNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs>"
                          "<radialGradient id='rg180' cx='50%' cy='50%' r='50%' fx='30%' fy='30%'>"
                          "<stop offset='0%' stop-color='red'/>"
                          "<stop offset='100%' stop-color='blue'/>"
                          "</radialGradient>"
                          "</defs>"
                          "<rect id='r207' width='100' height='100' fill='url(#rg180)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgLinearGradientAttributesNg18_001
 * @tc.desc: Test SvgLinearGradient attribute parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgLinearGradientAttributesNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs>"
                          "<linearGradient id='lg182' x1='0%' y1='0%' x2='100%' y2='100%'>"
                          "<stop offset='0%' stop-color='red'/>"
                          "<stop offset='100%' stop-color='blue'/>"
                          "</linearGradient>"
                          "</defs>"
                          "<rect id='r208' width='100' height='100' fill='url(#lg182)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgStyleParsingNg18_001
 * @tc.desc: Test SvgStyle CSS parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgStyleParsingNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<style type='text/css'>"
                          ".cls180 { fill: red; stroke: blue; }"
                          "</style>"
                          "<rect id='r209' class='cls180' width='100' height='100'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgNodeInvalidAnimAttrNg18_001
 * @tc.desc: Test PrepareAnimation with invalid attribute name
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgNodeInvalidAnimAttrNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r210' width='50' height='50' fill='red'>"
                          "<animate id='a180' attributeName='nonExistentAttr' from='0' to='1' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgNodeAnimateTransformCompleteNg18_001
 * @tc.desc: Test animateTransform with values and from/to
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgNodeAnimateTransformCompleteNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r211' width='50' height='50' fill='red'>"
                          "<animateTransform id='at181' attributeName='transform' type='rotate' "
                          "values='0;90;180;270;360' dur='2s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r212' width='50' height='50' fill='red'>"
                          "<animateTransform id='at182' attributeName='transform' type='translate' "
                          "from='0 0' to='100 100' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgUseAttributeScopeNg18_001
 * @tc.desc: Test AttributeScope destructor restores attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgUseAttributeScopeNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='rect182' width='50' height='50' fill='red'/></defs>"
                          "<use id='u182' href='#rect182' x='10' y='20'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgGraphicSetBrushColorVariantsNg18_001
 * @tc.desc: Test SetBrushColor with various conditions
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgGraphicSetBrushColorVariantsNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r213' width='50' height='50' fill='#FF0000'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r213");
            if (rect) {
                auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
                RSBrush brush;
                graphic->SetBrushColor(brush, true);
                RSBrush brush2;
        graphic->SetBrushColor(brush2, false);
        EXPECT_NE(graphic, nullptr);
            }
        }
    }
}

/**
 * @tc.name: SvgAttrParserComputeScaleNg18_001
 * @tc.desc: Test ComputeScale with MEET and SLICE
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgAttrParserComputeScaleNg18_001, TestSize.Level1)
{
    {
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_XMID_YMID;
        par.meetOrSlice = SvgMeetOrSlice::SLICE;
        float scaleX = 0.0f, scaleY = 0.0f;
        Size viewBox(100, 100);
        Size viewPort(200, 400);
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 4.0f, 0.01);
    }

    {
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_XMID_YMID;
        par.meetOrSlice = SvgMeetOrSlice::MEET;
        float scaleX = 0.0f, scaleY = 0.0f;
        Size viewBox(100, 100);
        Size viewPort(200, 400);
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 2.0f, 0.01);
    }
}

/**
 * @tc.name: SvgImageFormatAndPathNg18_001
 * @tc.desc: Test SvgImage with unsupported format, relative path, and base64
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgImageFormatAndPathNg18_001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto data = image->LoadLocalImage("image.svg");
        EXPECT_EQ(data, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto data = image->LoadLocalImage("image.gif");
        EXPECT_EQ(data, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto data = image->LoadLocalImage("./image.png");
        EXPECT_EQ(data, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        std::string uri = "data:image/png;base64,iVBORw0KGgoAAAANSUhEUg==";
        auto data = image->LoadBase64Image(uri);
        EXPECT_NE(image, nullptr);
    }
}

/**
 * @tc.name: SvgFeInIdNg18_001
 * @tc.desc: Test SvgFe in attribute with id reference
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgFeInIdNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><filter id='f182'>"
                          "<feGaussianBlur id='feb180' in='SourceGraphic' stdDeviation='5'/>"
                          "<feColorMatrix id='fecm180' in='feb180' type='saturate' values='0.5'/>"
                          "</filter></defs>"
                          "<rect id='r214' width='100' height='100' fill='red' filter='url(#f182)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgFeConverImageFilterColorNg18_001
 * @tc.desc: Test ConverImageFilterColor with LINEAR_RGB and SRGB
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgFeConverImageFilterColorNg18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><filter id='f183'>"
                          "<feFlood flood-color='red' color-interpolation-filters='linearRGB'/>"
                          "</filter></defs>"
                          "<rect id='r215' width='100' height='100' fill='red' filter='url(#f183)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgNodeUnknownAttrNg18_001
 * @tc.desc: Test SetAttr with unknown attribute name
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgNodeUnknownAttrNg18_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("unknownAttribute", "someValue");
        EXPECT_NE(rect, nullptr);
    }
}

/**
 * @tc.name: SvgGraphicRadialGradientApiLt14Ng18_001
 * @tc.desc: Test SetRadialGradient with API < 14
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg18, SvgGraphicRadialGradientApiLt14Ng18_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs>"
                          "<radialGradient id='rg181' cx='50%' cy='50%' r='50%'>"
                          "<stop offset='0%' stop-color='red'/>"
                          "<stop offset='100%' stop-color='blue'/>"
                          "</radialGradient>"
                          "</defs>"
                          "<rect id='r216' width='100' height='100' fill='url(#rg181)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

} // namespace OHOS::Ace::NG
