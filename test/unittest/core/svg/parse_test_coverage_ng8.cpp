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
}

} // namespace

class ParseCoverageNg8 : public testing::Test {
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
 * @tc.name: SvgNodeGetNodeIdFromUrlFormatsBattery001
 * @tc.desc: Test GetNodeIdFromUrl via clip-path with various URL formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeGetNodeIdFromUrlFormatsBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "clip-path=\"url(  '#cp1'  )\"/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetHref(), "cp1");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "clip-path='url(  \"#cp2\"  )'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetHref(), "cp2");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' "
                          "clip-path='url()'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                auto href = rect->attributes_.clipState.GetHref();
                EXPECT_EQ(href, "url()");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeGetNodeIdFromUrlFormatsBattery001P2
 * @tc.desc: Test GetNodeIdFromUrl via clip-path with malformed url formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeGetNodeIdFromUrlFormatsBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r4' x='10' y='10' width='80' height='80' "
                          "clip-path='url(#cp4'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r4");
            if (rect) {
                auto href = rect->attributes_.clipState.GetHref();
                EXPECT_EQ(href, "url(#cp4");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r5' x='10' y='10' width='80' height='80' "
                          "clip-path='url(nohash)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r5");
            if (rect) {
                auto href = rect->attributes_.clipState.GetHref();
                EXPECT_EQ(href, "url(nohash)");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r6' x='10' y='10' width='80' height='80' "
                          "clip-path='url(#  )'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r6");
            if (rect) {
                auto href = rect->attributes_.clipState.GetHref();
                EXPECT_EQ(href, "url(#  )");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBranchesBattery001
 * @tc.desc: Test SetAttr with various attribute names and values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeSetAttrBranchesBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "clip-rule='evenodd'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetClipRule(), SvgRuleType::SVG_RULE_EVENODD);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "clip-rule='nonzero'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetClipRule(), SvgRuleType::SVG_RULE_NONEZERO);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<clipPath id='cp1' clipPathUnits='objectBoundingBox'>"
                          "<rect x='0' y='0' width='1' height='1'/>"
                          "</clipPath></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto cp = FindNodeById(svgDom->root_, "cp1");
            if (cp) {
                EXPECT_EQ(cp->attributes_.clipState.GetClipPathUnits(),
                    SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBranchesBattery001P2
 * @tc.desc: Test SetAttr with fill-opacity, fill-rule, font-size and href
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeSetAttrBranchesBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' "
                          "fill='red' fill-opacity='1.5'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.fillState.GetOpacity().GetValue(), 1.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r4' x='10' y='10' width='80' height='80' "
                          "fill='red' fill-rule='evenodd'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r4");
            if (rect) {
                EXPECT_TRUE(rect->attributes_.fillState.IsEvenodd());
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<text id='t1' font-size='-10'>hello</text></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto text = FindNodeById(svgDom->root_, "t1");
            if (text) {
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u1' href='#sym1'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u1");
            if (useNode) {
                EXPECT_EQ(useNode->attributes_.href, "sym1");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBranchesBattery001P3
 * @tc.desc: Test SetAttr with href without hash, mask and opacity
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeSetAttrBranchesBattery001P3, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u2' href='sym2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u2");
            if (useNode) {
                EXPECT_TRUE(useNode->attributes_.href.empty());
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r5' x='10' y='10' width='80' height='80' "
                          "mask='url(#m1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r5");
            if (rect) {
                EXPECT_EQ(rect->attributes_.maskId, "url(#m1)");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r6' x='10' y='10' width='80' height='80' "
                          "opacity='0.7'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r6");
            if (rect) {
                EXPECT_TRUE(rect->attributes_.hasOpacity);
                EXPECT_NEAR(rect->attributes_.opacity, 0.7, 0.01);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBranchesBattery001P4
 * @tc.desc: Test SetAttr with stroke-dasharray, miterlimit and line-width
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeSetAttrBranchesBattery001P4, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r7' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='2' stroke-dasharray='5 3' "
                          "stroke-dashoffset='2.5'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r7");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetLineDash().dashOffset, 2.5, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r8' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='2' stroke-miterlimit='0.5'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r8");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetMiterLimit(), 4.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r9' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='-5'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r9");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetLineWidth().Value(), 1.0, 0.01);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBranchesBattery001P5
 * @tc.desc: Test SetAttr with transform-origin and xlink:href
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeSetAttrBranchesBattery001P5, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r10' x='10' y='10' width='80' height='80' "
                          "transform-origin='50px 50px'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r10");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.transformOrigin.first.Value(), 50.0, 0.01);
                EXPECT_NEAR(rect->attributes_.transformOrigin.second.Value(), 50.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u3' xlink:href='#sym3'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u3");
            if (useNode) {
                EXPECT_EQ(useNode->attributes_.href, "sym3");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeCompatibleFillStrokeBattery001
 * @tc.desc: Test SetCompatibleFill and SetCompatibleStroke via fill/stroke url() and none
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeCompatibleFillStrokeBattery001, TestSize.Level1)
{
    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->SetAttr("fill", "none");
        EXPECT_EQ(node->attributes_.fillState.GetColor(), Color::TRANSPARENT);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->SetAttr("stroke", "none");
        EXPECT_EQ(node->attributes_.strokeState.GetColor(), Color::TRANSPARENT);
    }
}

/**
 * @tc.name: SvgNodeProcessSvgStyleHrefRenderBattery001
 * @tc.desc: Test ProcessSvgStyle hrefRender_ branches for mask and filter
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeProcessSvgStyleHrefRenderBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><mask id='m1'><rect width='100' height='100' fill='white'/></mask></defs>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "mask='url(#m1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                EXPECT_EQ(rect->hrefMaskId_, "");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><filter id='f1'></filter></defs>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "filter='url(#f1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                EXPECT_EQ(rect->hrefFilterId_, "");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g opacity='0.5'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' fill='red'/>"
                          "</g></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                (void)rect->opacity_;
            }
        }
    }
}

/**
 * @tc.name: SvgNodeDrawLengthRuleBattery001
 * @tc.desc: Test Draw(canvas, lengthRule) with various conditions
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeDrawLengthRuleBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        node->Draw(mockCanvas, rule);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' fill='red'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                rect->Draw(mockCanvas, rule);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeOnDrawTraversedBattery001
 * @tc.desc: Test OnDrawTraversed with smoothEdge and colorFilter
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeOnDrawTraversedBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='g1'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' fill='red'/>"
                          "</g></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto g = FindNodeById(svgDom->root_, "g1");
            if (g) {
                g->smoothEdge_ = 2.0f;
                Size viewPort(100, 100);
                std::optional<Color> color = std::nullopt;
                g->OnDrawTraversed(mockCanvas, viewPort, color);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='g2'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' fill='blue'/>"
                          "</g></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto g = FindNodeById(svgDom->root_, "g2");
            if (g) {
                g->smoothEdge_ = 1.5f;
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                g->OnDrawTraversed(mockCanvas, rule);
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicSetPenStyleBattery001
 * @tc.desc: Test SetPenStyle with various lineCap, lineJoin, and lineDash
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicSetPenStyleBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->attributes_.strokeState.SetLineCap(LineCapStyle::ROUND);
        graphic->attributes_.strokeState.SetLineJoin(LineJoinStyle::ROUND);
        graphic->attributes_.strokeState.SetLineWidth(Dimension(2.0));
        RSPen pen;
        graphic->SetPenStyle(pen);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->attributes_.strokeState.SetLineCap(LineCapStyle::SQUARE);
        graphic->attributes_.strokeState.SetLineJoin(LineJoinStyle::BEVEL);
        graphic->attributes_.strokeState.SetLineWidth(Dimension(2.0));
        RSPen pen;
        graphic->SetPenStyle(pen);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->attributes_.strokeState.SetLineCap(LineCapStyle::BUTT);
        graphic->attributes_.strokeState.SetLineJoin(LineJoinStyle::MITER);
        graphic->attributes_.strokeState.SetLineWidth(Dimension(2.0));
        RSPen pen;
        graphic->SetPenStyle(pen);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->attributes_.strokeState.SetLineWidth(Dimension(2.0));
        RSPen pen;
        graphic->SetPenStyle(pen);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->attributes_.strokeState.SetLineWidth(Dimension(2.0));
        std::vector<double> dashVec = {5.0, 3.0, 2.0}; // odd count
        graphic->attributes_.strokeState.SetLineDash(dashVec);
        RSPen pen;
        graphic->SetPenStyle(pen);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->attributes_.strokeState.SetLineWidth(Dimension(2.0));
        std::vector<double> dashVec(1025, 1.0); // > MAX_LINE_DASH_SIZE
        graphic->attributes_.strokeState.SetLineDash(dashVec);
        RSPen pen;
        graphic->SetPenStyle(pen);
    }
}

/**
 * @tc.name: SvgGraphicUpdateStrokeStyleBattery002
 * @tc.desc: Test UpdateStrokeStyle with lineCap BUTT, lineJoin MITER, antiAlias
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicUpdateStrokeStyleBattery002, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='2' "
                          "stroke-linecap='butt' stroke-linejoin='miter'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto result = graphic->UpdateStrokeStyle(false);
                    EXPECT_TRUE(result);
                }
            }
        }
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        ImageColorFilter filterInfo;
        filterInfo.colorFilterMatrix_ = std::make_shared<std::vector<float>>(20, 0.0f);
        graphic->colorFilter_ = filterInfo;
        graphic->attributes_.strokeState.SetLineWidth(Dimension(2.0));
        auto result = graphic->UpdateStrokeStyle();
        EXPECT_TRUE(result);
    }
}

/**
 * @tc.name: SvgGraphicGetStrokeTypeBattery002
 * @tc.desc: Test GetStrokeType with gradient href
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicGetStrokeTypeBattery002, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        auto strokeType = graphic->GetStrokeType();
        EXPECT_EQ(strokeType, PaintType::NONE);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "stroke='green' stroke-width='2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto strokeType = graphic->GetStrokeType();
                    EXPECT_EQ(strokeType, PaintType::COLOR);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicInitPenFillBattery001
 * @tc.desc: Test InitPenFill with different PaintType values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicInitPenFillBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    Rect containerRect(0, 0, 100, 100);
                    Size viewPort(100, 100);
                    SvgCoordinateSystemContext ctx(containerRect, viewPort);
                    RSPen pen;
                    auto result = graphic->InitPenFill(pen, ctx, PaintType::COLOR);
                    EXPECT_TRUE(result);
                }
            }
        }
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        RSPen pen;
        auto result = graphic->InitPenFill(pen, ctx, PaintType::PATTERN);
        EXPECT_TRUE(result);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        RSPen pen;
        auto result = graphic->InitPenFill(pen, ctx, static_cast<PaintType>(99));
        EXPECT_TRUE(result);
    }
}

/**
 * @tc.name: SvgGraphicOnDrawLengthRuleBattery001
 * @tc.desc: Test OnDraw(canvas, lengthRule) with invalid path and fill/stroke types
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicOnDrawLengthRuleBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        graphic->OnDraw(mockCanvas, rule);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "fill='red' stroke='blue' stroke-width='2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    Rect containerRect(0, 0, 100, 100);
                    Size viewPort(100, 100);
                    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                    graphic->OnDraw(mockCanvas, rule);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicSetRadialGradientBattery001
 * @tc.desc: Test SetRadialGradient with and without focal point
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicSetRadialGradientBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><radialGradient id='rg1' cx='50%' cy='50%' r='50%' fx='30%' fy='30%'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</radialGradient></defs>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "fill='url(#rg1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    Size viewPort(100, 100);
                    graphic->UpdateFillGradient(viewPort);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><radialGradient id='rg2' cx='50%' cy='50%' r='50%'>"
                          "<stop offset='0' stop-color='green'/>"
                          "<stop offset='1' stop-color='yellow'/>"
                          "</radialGradient></defs>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "fill='url(#rg2)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    Size viewPort(100, 100);
                    graphic->UpdateFillGradient(viewPort);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicOpacitySetBattery001
 * @tc.desc: Test SetBrushOpacity and SetPenOpacity
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicOpacitySetBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "fill='red' opacity='0.5'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    RSBrush brush;
                    graphic->SetBrushOpacity(brush);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "stroke='blue' stroke-width='2' opacity='0.8'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    RSPen pen;
                    graphic->SetPenOpacity(pen);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicColorFilterBattery001
 * @tc.desc: Test AddColorFilterEffect with no filter and with matrix filter
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicColorFilterBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        RSPen pen;
        graphic->AddColorFilterEffect(pen);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        ImageColorFilter filterInfo;
        filterInfo.colorFilterMatrix_ = std::make_shared<std::vector<float>>(20, 0.0f);
        (*filterInfo.colorFilterMatrix_)[0] = 1.0f;
        (*filterInfo.colorFilterMatrix_)[6] = 1.0f;
        (*filterInfo.colorFilterMatrix_)[12] = 1.0f;
        (*filterInfo.colorFilterMatrix_)[18] = 1.0f;
        graphic->colorFilter_ = filterInfo;
        RSPen pen;
        graphic->AddColorFilterEffect(pen);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        ImageColorFilter filterInfo;
        graphic->colorFilter_ = filterInfo;
        RSPen pen;
        graphic->AddColorFilterEffect(pen);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        RSFilter filter;
        graphic->UpdateColorFilter(filter);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        ImageColorFilter filterInfo;
        filterInfo.colorFilterMatrix_ = std::make_shared<std::vector<float>>(20, 0.0f);
        (*filterInfo.colorFilterMatrix_)[0] = 1.0f;
        graphic->colorFilter_ = filterInfo;
        RSFilter filter;
        graphic->UpdateColorFilter(filter);
    }
}

/**
 * @tc.name: SvgGraphicDumpDrawPathBattery001
 * @tc.desc: Test DumpDrawPathInfo with null context and valid context
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicDumpDrawPathBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        RSRecordingPath path;
        graphic->DumpDrawPathInfo(path);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' fill='red'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    RSRecordingPath path;
                    graphic->DumpDrawPathInfo(path);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicSetBrushPatternBattery001
 * @tc.desc: Test SetBrushPattern with null context and null pattern node
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicSetBrushPatternBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->fillState_.SetHref("somePattern");
        MockCanvas mockCanvas;
        SetupMockCanvas(mockCanvas);
        RSBrush brush;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        auto result = graphic->SetBrushPattern(mockCanvas, brush, ctx);
        EXPECT_FALSE(result);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    graphic->fillState_.SetHref("nonexistent_pattern");
                    MockCanvas mockCanvas;
                    SetupMockCanvas(mockCanvas);
                    RSBrush brush;
                    Rect containerRect(0, 0, 100, 100);
                    Size viewPort(100, 100);
                    SvgCoordinateSystemContext ctx(containerRect, viewPort);
                    auto result = graphic->SetBrushPattern(mockCanvas, brush, ctx);
                    EXPECT_FALSE(result);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseOnInitStyleBattery001
 * @tc.desc: Test SvgUse::OnInitStyle sets useOffsetX/Y
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgUseOnInitStyleBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><rect id='sym1' width='50' height='50'/></defs>"
                          "<use id='u1' href='#sym1' x='10' y='20'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u1");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    EXPECT_NEAR(use->useOffsetX_, 0.0, 0.01);
                    EXPECT_NEAR(use->useOffsetY_, 0.0, 0.01);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseParseAttrBattery002
 * @tc.desc: Test ParseAndSetSpecializedAttr with height, width, viewBox variants
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgUseParseAttrBattery002, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u1' href='#sym1' height='50'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u1");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    EXPECT_NEAR(use->useAttr_.height.Value(), 50.0, 0.01);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u2' href='#sym1' width='60'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u2");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    EXPECT_NEAR(use->useAttr_.width.Value(), 60.0, 0.01);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseParseAttrBattery002P2
 * @tc.desc: Test ParseAndSetSpecializedAttr with viewBox variants and automirror
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgUseParseAttrBattery002P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u3' viewBox=''/></svg>";
        auto svgDom = ParseSvgDom(svg);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u4' viewBox='0 0 80 60'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u4");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    EXPECT_EQ(use->useAttr_.viewBox.Width(), 80.0);
                    EXPECT_EQ(use->useAttr_.viewBox.Height(), 60.0);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u5' automirror='false'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u5");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    EXPECT_FALSE(use->useAttr_.autoMirror);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgNodeOnClipPathInvalidBattery001
 * @tc.desc: Test OnClipPath with invalid clipPath
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeOnClipPathInvalidBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><clipPath id='cp1'></clipPath></defs>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "clip-path='url(#cp1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                Size viewPort(100, 100);
                rect->OnClipPath(mockCanvas, viewPort);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><rect id='notClip' width='50' height='50'/></defs>"
                          "<rect id='r2' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                rect->hrefClipPath_ = "notClip";
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgCoordinateSystemContext ctx(containerRect, viewPort);
                rect->OnClipPath(mockCanvas, ctx);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeStrokeDasharrayEmptyBattery001
 * @tc.desc: Test stroke-dasharray empty => early return
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeStrokeDasharrayEmptyBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='2' stroke-dasharray=''/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                EXPECT_TRUE(rect->attributes_.strokeState.GetLineDash().lineDash.empty());
            }
        }
    }
}

/**
 * @tc.name: SvgNodeFillOpacityClampBattery001
 * @tc.desc: Test fill-opacity and stroke-opacity clamping
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeFillOpacityClampBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "fill='red' fill-opacity='-0.5'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.fillState.GetOpacity().GetValue(), 0.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "stroke='blue' stroke-width='2' stroke-opacity='2.0'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetOpacity().GetValue(), 1.0, 0.01);
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicPenGradientNullBattery001
 * @tc.desc: Test SetPenLinearGradient and SetPenRadialGradient with null context
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicPenGradientNullBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        RSPen pen;
        auto result = graphic->SetPenLinearGradient(pen, ctx);
        EXPECT_FALSE(result);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        RSPen pen;
        auto result = graphic->SetPenRadialGradient(pen, ctx);
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgGraphicBrushGradientNullBattery001
 * @tc.desc: Test SetBrushLinearGradient and SetBrushRadialGradient with null context
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicBrushGradientNullBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        RSBrush brush;
        auto result = graphic->SetBrushLinearGradient(brush, ctx);
        EXPECT_FALSE(result);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        RSBrush brush;
        auto result = graphic->SetBrushRadialGradient(brush, ctx);
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgNodeProcessChildStyleBattery001
 * @tc.desc: Test ProcessChildStyle with passStyle_ and inheritStyle_
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeProcessChildStyleBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='g1' fill='red'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80'/>"
                          "</g></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto g = FindNodeById(svgDom->root_, "g1");
            if (g) {
                SvgInitStyleProcessInfo info;
                info.svgNode = g;
                info.childIndex = 0;
                std::stack<std::pair<SvgInitStyleProcessInfo, const SvgBaseAttribute*>> st;
                st.emplace(g, &g->attributes_);
                auto& top = st.top();
                auto result = g->ProcessChildStyle(top.first, st);
                EXPECT_FALSE(result);
            }
        }
    }

    {
        auto node = AceType::MakeRefPtr<SvgG>();
        node->passStyle_ = true;
        SvgInitStyleProcessInfo info;
        info.svgNode = node;
        info.childIndex = 0;
        std::stack<std::pair<SvgInitStyleProcessInfo, const SvgBaseAttribute*>> st;
        st.emplace(node, nullptr);
        auto& top = st.top();
        auto result = node->ProcessChildStyle(top.first, st);
        EXPECT_TRUE(result);
    }
}

/**
 * @tc.name: SvgNodeInitStyleDfsBattery001
 * @tc.desc: Test InitStyleDfs with null parent
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeInitStyleDfsBattery001, TestSize.Level1)
{
    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        WeakPtr<SvgNode> nullWeak;
        SvgBaseAttribute attr;
        node->InitStyleDfs(nullWeak, attr);
    }
}

/**
 * @tc.name: SvgNodeDrawIsDrawingGuardBattery001
 * @tc.desc: Test Draw with isDrawing_ = true
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeDrawIsDrawingGuardBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->isDrawing_ = true;
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        node->Draw(mockCanvas, viewPort, color);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->isDrawing_ = true;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        node->Draw(mockCanvas, rule);
    }
}

/**
 * @tc.name: SvgGraphicSetGradientFillStyleBattery001
 * @tc.desc: Test SetGradientFillStyle with center == focal and center != focal
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicSetGradientFillStyleBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><radialGradient id='rg1' cx='50%' cy='50%' r='50%'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</radialGradient></defs>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "fill='url(#rg1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    Size viewPort(100, 100);
                    graphic->UpdateFillGradient(viewPort);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><radialGradient id='rg2' cx='50%' cy='50%' r='50%' fx='20%' fy='20%'>"
                          "<stop offset='0' stop-color='green'/>"
                          "<stop offset='1' stop-color='yellow'/>"
                          "</radialGradient></defs>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "fill='url(#rg2)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    Size viewPort(100, 100);
                    graphic->UpdateFillGradient(viewPort);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgNodeAdjustContentAreaBattery001
 * @tc.desc: Test AdjustContentAreaByViewBox via Draw with isRootNode_
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeAdjustContentAreaBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        std::string svg = "<svg width='200' height='200' viewBox='0 0 100 100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto root = svgDom->root_;
            if (root) {
                root->isRootNode_ = true;
                root->hrefClipPath_.clear();
                Size viewPort(200, 200);
                std::optional<Color> color = std::nullopt;
                root->Draw(mockCanvas, viewPort, color);
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicStrokeGradientRadialBattery001
 * @tc.desc: Test SetStrokeGradientStyle with radial gradient center==focal and center!=focal
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgGraphicStrokeGradientRadialBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->SetStrokeGradientStyle(1.0);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        OHOS::Ace::Gradient gradient;
        graphic->attributes_.strokeState.SetGradient(gradient);
        graphic->SetStrokeGradientStyle(1.0);
    }
}

/**
 * @tc.name: SvgNodeOnTransformBattery001
 * @tc.desc: Test OnTransform with empty and non-empty transform
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg8, SvgNodeOnTransformBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "transform='translate(10,20)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                EXPECT_TRUE(rect->transform_.empty());
                Size viewPort(100, 100);
                rect->OnTransform(mockCanvas, viewPort);
            }
        }
    }
}

} // namespace OHOS::Ace::NG
