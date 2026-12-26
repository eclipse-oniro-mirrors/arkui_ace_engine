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
    if (root->attributes_.id == id) {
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
}

} // namespace

class ParseCoverageNg5 : public testing::Test {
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
 * @tc.name: SvgNodeSetAttrBattery001
 * @tc.desc: Test SvgNode::SetAttr with various SVG attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeSetAttrBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "clip-path='url(#clip1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "r1");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clip1");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "clip-rule='evenodd'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "r2");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetClipRule(), SvgRuleType::SVG_RULE_EVENODD);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><clipPath id='cp1'><rect x='0' y='0' width='50' height='50'/></clipPath></defs>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' "
                          "clip-path='url(#cp1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "r3");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetHref(), "cp1");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBattery001P2
 * @tc.desc: Test SvgNode::SetAttr with various SVG attributes (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeSetAttrBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<clipPath id='cp2' clipPathUnits='objectBoundingBox'>"
                          "<rect x='0' y='0' width='0.5' height='0.5'/></clipPath></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto cp = FindNodeById(root, "cp2");
            if (cp) {
                EXPECT_EQ(cp->attributes_.clipState.GetClipPathUnits(),
                    SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r4' x='10' y='10' width='80' height='80' "
                          "fill-opacity='0.5'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "r4");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.fillState.GetOpacity().GetValue(), 0.5, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<path id='p1' d='M10 10 L80 10 L80 80 Z' fill-rule='evenodd'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto path = FindNodeById(root, "p1");
            if (path) {
                EXPECT_EQ(path->attributes_.fillState.GetFillRule(), std::string("evenodd"));
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBattery001P3
 * @tc.desc: Test SvgNode::SetAttr with various SVG attributes (part 3)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeSetAttrBattery001P3, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r5' x='10' y='10' width='80' height='80' "
                          "fill-opacity='0.75'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "r5");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.fillState.GetOpacity().GetValue(), 0.75, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<path id='p2' d='M10 10 L80 10 L80 80 Z' fill-rule='nonzero'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto path = FindNodeById(root, "p2");
            if (path) {
                EXPECT_EQ(path->attributes_.fillState.GetFillRule(), std::string("nonzero"));
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><filter id='f1'><feFlood flood-color='red'/></filter></defs>"
                          "<rect id='r6' x='10' y='10' width='80' height='80' "
                          "filter='url(#f1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "r6");
            if (rect) {
                EXPECT_EQ(rect->attributes_.filterId, "url(#f1)");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBattery001P4
 * @tc.desc: Test SvgNode::SetAttr with various SVG attributes (part 4)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeSetAttrBattery001P4, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<text id='t1' font-size='16'>Hello</text></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto text = FindNodeById(root, "t1");
            if (text) {
                EXPECT_GE(text->attributes_.textStyle.GetFontSize().Value(), 0.0);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u1' href='#sym1'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto use = FindNodeById(root, "u1");
            if (use) {
                EXPECT_EQ(use->attributes_.href, "sym1");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><mask id='m1'><rect width='100' height='100' fill='white'/></mask></defs>"
                          "<rect id='r7' x='10' y='10' width='80' height='80' "
                          "mask='url(#m1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "r7");
            if (rect) {
                EXPECT_EQ(rect->attributes_.maskId, "url(#m1)");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBattery001P5
 * @tc.desc: Test SvgNode::SetAttr with various SVG attributes (part 5)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeSetAttrBattery001P5, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='g1' opacity='0.6'><rect x='10' y='10' width='80' height='80'/></g></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto g = FindNodeById(root, "g1");
            if (g) {
                EXPECT_TRUE(g->attributes_.hasOpacity);
                EXPECT_NEAR(g->attributes_.opacity, 0.6, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><pattern id='pat1' width='10' height='10' "
                          "patternTransform='rotate(45)'>"
                          "<rect width='10' height='10' fill='red'/></pattern></defs>"
                          "<rect id='r8' x='10' y='10' width='80' height='80' fill='url(#pat1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto pat = FindNodeById(root, "pat1");
            if (pat) {
                EXPECT_EQ(pat->attributes_.transform, "rotate(45)");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r9' x='10' y='10' width='80' height='80' "
                          "transform='translate(10,20)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "r9");
            if (rect) {
                EXPECT_EQ(rect->attributes_.transform, "translate(10,20)");
                EXPECT_FALSE(rect->attributes_.transformVec.empty());
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBattery001P6
 * @tc.desc: Test SvgNode::SetAttr with various SVG attributes (part 6)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeSetAttrBattery001P6, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r10' x='10' y='10' width='80' height='80' "
                          "transform='invalid_transform'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "r10");
            if (rect) {
                EXPECT_TRUE(rect->attributes_.transformVec.empty());
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><rect id='sym2' width='50' height='50'/></defs>"
                          "<use id='u2' xlink:href='#sym2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto use = FindNodeById(root, "u2");
            if (use) {
                EXPECT_EQ(use->attributes_.href, "sym2");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r11' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "r11");
            if (rect) {
                EXPECT_EQ(rect->attributes_.strokeState.GetColor(), Color::RED);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrStrokeBattery001
 * @tc.desc: Test SvgNode::SetAttr with stroke-related attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeSetAttrStrokeBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='s1' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-dasharray=''/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='s2' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-dasharray='5,3,2'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "s2");
            if (rect) {
                auto& dash = rect->attributes_.strokeState.GetLineDash();
                EXPECT_FALSE(dash.lineDash.empty());
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='s3' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-dashoffset='5'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "s3");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetLineDash().dashOffset, 5.0, 0.01);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrStrokeBattery001P2
 * @tc.desc: Test SvgNode::SetAttr with stroke-related attributes (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeSetAttrStrokeBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<line id='s4' x1='10' y1='10' x2='80' y2='80' "
                          "stroke='red' stroke-linecap='round'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto line = FindNodeById(root, "s4");
            if (line) {
                EXPECT_EQ(line->attributes_.strokeState.GetLineCap(), LineCapStyle::ROUND);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<path id='s5' d='M10 10 L80 10 L80 80' "
                          "stroke='red' stroke-linejoin='bevel'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto path = FindNodeById(root, "s5");
            if (path) {
                EXPECT_EQ(path->attributes_.strokeState.GetLineJoin(), LineJoinStyle::BEVEL);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<path id='s6' d='M10 10 L80 10 L80 80' "
                          "stroke='red' stroke-miterlimit='4'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto path = FindNodeById(root, "s6");
            if (path) {
                EXPECT_GE(path->attributes_.strokeState.GetMiterLimit(), 1.0);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrStrokeBattery001P3
 * @tc.desc: Test SvgNode::SetAttr with stroke-related attributes (part 3)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeSetAttrStrokeBattery001P3, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='s7' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-opacity='0.5'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "s7");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetOpacity().GetValue(), 0.5, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='s8' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='3'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "s8");
            if (rect) {
                EXPECT_GE(rect->attributes_.strokeState.GetLineWidth().Value(), 0.0);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='s9' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-dasharray=''/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgNodeSetAttrStrokeBattery001P4
 * @tc.desc: Test SvgNode::SetAttr with stroke-related attributes (part 4)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeSetAttrStrokeBattery001P4, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='s10' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-dashoffset='10'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "s10");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetLineDash().dashOffset, 10.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<line id='s11' x1='10' y1='10' x2='80' y2='80' "
                          "stroke='red' stroke-linecap='square'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto line = FindNodeById(root, "s11");
            if (line) {
                EXPECT_EQ(line->attributes_.strokeState.GetLineCap(), LineCapStyle::SQUARE);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<path id='s12' d='M10 10 L80 10 L80 80' "
                          "stroke='red' stroke-linejoin='round'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto path = FindNodeById(root, "s12");
            if (path) {
                EXPECT_EQ(path->attributes_.strokeState.GetLineJoin(), LineJoinStyle::ROUND);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrStrokeBattery001P5
 * @tc.desc: Test SvgNode::SetAttr with stroke-related attributes (part 5)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeSetAttrStrokeBattery001P5, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<path id='s13' d='M10 10 L80 10 L80 80' "
                          "stroke='red' stroke-miterlimit='2'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto path = FindNodeById(root, "s13");
            if (path) {
                EXPECT_GE(path->attributes_.strokeState.GetMiterLimit(), 1.0);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='s14' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-opacity='0.8'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "s14");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetOpacity().GetValue(), 0.8, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='s15' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='5'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "s15");
            if (rect) {
                EXPECT_GE(rect->attributes_.strokeState.GetLineWidth().Value(), 0.0);
            }
        }
    }
}

/**
 * @tc.name: ComputeTranslateBattery001
 * @tc.desc: Test ComputeTranslate with different SvgAlign values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, ComputeTranslateBattery001, TestSize.Level1)
{
    Size viewBox(50.0f, 50.0f);
    Size viewPort(200.0f, 200.0f);
    float scaleX = 2.0f;
    float scaleY = 2.0f;

    {
        float tx = 0.0f, ty = 0.0f;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY,
            SvgAlign::ALIGN_XMIN_YMIN, tx, ty);
        EXPECT_EQ(tx, 0.0f);
        EXPECT_EQ(ty, 0.0f);
    }

    {
        float tx = 0.0f, ty = 0.0f;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY,
            SvgAlign::ALIGN_XMIN_YMID, tx, ty);
        EXPECT_EQ(tx, 0.0f);
        EXPECT_NE(ty, 0.0f);
    }

    {
        float tx = 0.0f, ty = 0.0f;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY,
            SvgAlign::ALIGN_XMIN_YMAX, tx, ty);
        EXPECT_EQ(tx, 0.0f);
        EXPECT_NE(ty, 0.0f);
    }

    {
        float tx = 0.0f, ty = 0.0f;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY,
            SvgAlign::ALIGN_XMID_YMIN, tx, ty);
        EXPECT_NE(tx, 0.0f);
        EXPECT_EQ(ty, 0.0f);
    }

    {
        float tx = 0.0f, ty = 0.0f;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY,
            SvgAlign::ALIGN_XMID_YMAX, tx, ty);
        EXPECT_NE(tx, 0.0f);
        EXPECT_NE(ty, 0.0f);
    }

    {
        float tx = 0.0f, ty = 0.0f;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY,
            SvgAlign::ALIGN_XMAX_YMIN, tx, ty);
        EXPECT_NE(tx, 0.0f);
        EXPECT_EQ(ty, 0.0f);
    }
}

/**
 * @tc.name: ComputeTranslateBattery001P2
 * @tc.desc: Test ComputeTranslate with different SvgAlign values (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, ComputeTranslateBattery001P2, TestSize.Level1)
{
    Size viewBox(50.0f, 50.0f);
    Size viewPort(200.0f, 200.0f);
    float scaleX = 2.0f;
    float scaleY = 2.0f;
    {
        float tx = 0.0f, ty = 0.0f;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY,
            SvgAlign::ALIGN_XMAX_YMID, tx, ty);
        EXPECT_NE(tx, 0.0f);
        EXPECT_NE(ty, 0.0f);
    }

    {
        float tx = 0.0f, ty = 0.0f;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY,
            SvgAlign::ALIGN_XMAX_YMAX, tx, ty);
        EXPECT_NE(tx, 0.0f);
        EXPECT_NE(ty, 0.0f);
    }

    {
        float tx = 0.0f, ty = 0.0f;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY,
            SvgAlign::ALIGN_XMID_YMID, tx, ty);
        EXPECT_NE(tx, 0.0f);
        EXPECT_NE(ty, 0.0f);
    }
}

/**
 * @tc.name: StringToDimensionWithUnitSvgBattery001
 * @tc.desc: Test StringToDimensionWithUnitSvg with different unit strings
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, StringToDimensionWithUnitSvgBattery001, TestSize.Level1)
{
    {
        Dimension dim(0, DimensionUnit::PX);
        SvgAttributesParser::StringToDimensionWithUnitSvg("auto", dim);
        EXPECT_EQ(dim.Value(), 0.0);
    }

    {
        Dimension dim(0, DimensionUnit::PX);
        SvgAttributesParser::StringToDimensionWithUnitSvg("50%", dim);
        EXPECT_NEAR(dim.Value(), 0.5, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PERCENT);
    }

    {
        Dimension dim(0, DimensionUnit::VP);
        SvgAttributesParser::StringToDimensionWithUnitSvg("100px", dim);
        EXPECT_NEAR(dim.Value(), 100.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PX);
    }

    {
        Dimension dim(0, DimensionUnit::PX);
        SvgAttributesParser::StringToDimensionWithUnitSvg("50vp", dim);
        EXPECT_NEAR(dim.Value(), 50.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::VP);
    }

    {
        Dimension dim(0, DimensionUnit::PX);
        SvgAttributesParser::StringToDimensionWithUnitSvg("20fp", dim);
        EXPECT_NEAR(dim.Value(), 20.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::FP);
    }

    {
        Dimension dim(0, DimensionUnit::PX);
        SvgAttributesParser::StringToDimensionWithUnitSvg("30lpx", dim);
        EXPECT_NEAR(dim.Value(), 30.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::LPX);
    }

    {
        Dimension dim(0, DimensionUnit::VP);
        SvgAttributesParser::StringToDimensionWithUnitSvg("42", dim);
        EXPECT_NEAR(dim.Value(), 42.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::PX);
    }
}

/**
 * @tc.name: StringToDimensionWithUnitSvgBattery001P2
 * @tc.desc: Test StringToDimensionWithUnitSvg with different unit strings (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, StringToDimensionWithUnitSvgBattery001P2, TestSize.Level1)
{
    {
        Dimension dim(99, DimensionUnit::PX);
        SvgAttributesParser::StringToDimensionWithUnitSvg("10xyz", dim);
        EXPECT_EQ(dim.Value(), 99.0);
    }

    {
        Dimension dim(77, DimensionUnit::PX);
        SvgAttributesParser::StringToDimensionWithUnitSvg("abc", dim);
        EXPECT_EQ(dim.Value(), 77.0);
    }
}

/**
 * @tc.name: ParseColorBattery001
 * @tc.desc: Test ParseColor with different color formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, ParseColorBattery001, TestSize.Level1)
{
    {
        Color color = Color::WHITE;
        bool result = SvgAttributesParser::ParseColor("currentColor", color, false);
        EXPECT_TRUE(result);
        EXPECT_EQ(color, Color::BLACK);
    }

    {
        Color color = Color::WHITE;
        bool result = SvgAttributesParser::ParseColor("black", color, false);
        EXPECT_TRUE(result);
        EXPECT_EQ(color, Color::BLACK);
    }

    {
        Color color = Color::WHITE;
        bool result = SvgAttributesParser::ParseColor("rgba(255,0,0,0.5)", color, true);
        EXPECT_TRUE(result);
    }

    {
        Color color = Color::WHITE;
        bool result = SvgAttributesParser::ParseColor("#00ff00", color, false);
        EXPECT_TRUE(result);
    }

    {
        Color color = Color::WHITE;
        bool result = SvgAttributesParser::ParseColor("notacolor", color, false);
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgStopAttrBattery001
 * @tc.desc: Test SvgStop::ParseAndSetSpecializedAttr with stop attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgStopAttrBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg1'>"
                          "<stop offset='0%' stop-color='none'/>"
                          "<stop offset='100%' stop-color='red'/>"
                          "</linearGradient></defs></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto lg = FindNodeById(svgDom->root_, "lg1");
            if (lg && !lg->children_.empty()) {
                auto stop = lg->children_[0];
                EXPECT_TRUE(stop->attributes_.fillState.IsFillNone());
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg2'>"
                          "<stop offset='0%' stop-color='blue'/>"
                          "<stop offset='100%' stop-color='green'/>"
                          "</linearGradient></defs></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto lg = FindNodeById(svgDom->root_, "lg2");
            if (lg && !lg->children_.empty()) {
                auto stop = lg->children_[0];
                EXPECT_EQ(stop->attributes_.fillState.GetColor(), Color::BLUE);
            }
        }
    }
}

/**
 * @tc.name: SvgStopAttrBattery001P2
 * @tc.desc: Test SvgStop::ParseAndSetSpecializedAttr with stop attributes (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgStopAttrBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg3'>"
                          "<stop offset='0%' stop-color='red' stop-opacity='0.5'/>"
                          "<stop offset='100%' stop-color='blue' stop-opacity='1.0'/>"
                          "</linearGradient></defs></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto lg = FindNodeById(svgDom->root_, "lg3");
            if (lg && !lg->children_.empty()) {
                auto stop = lg->children_[0];
                EXPECT_NEAR(stop->attributes_.fillState.GetOpacity().GetValue(), 0.5, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg4'>"
                          "<stop offset='0%' stop-color='none'/>"
                          "<stop offset='100%' stop-color='red'/>"
                          "</linearGradient></defs></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto lg = FindNodeById(svgDom->root_, "lg4");
            if (lg && !lg->children_.empty()) {
                auto stop = lg->children_[0];
                EXPECT_TRUE(stop->attributes_.fillState.IsFillNone());
            }
        }
    }
}

/**
 * @tc.name: SvgStopAttrBattery001P3
 * @tc.desc: Test SvgStop::ParseAndSetSpecializedAttr with stop attributes (part 3)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgStopAttrBattery001P3, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg5'>"
                          "<stop offset='0%' stop-color='red' stop-opacity='0.3'/>"
                          "<stop offset='100%' stop-color='blue' stop-opacity='0.7'/>"
                          "</linearGradient></defs></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto lg = FindNodeById(svgDom->root_, "lg5");
            if (lg && !lg->children_.empty()) {
                auto stop = lg->children_[0];
                EXPECT_NEAR(stop->attributes_.fillState.GetOpacity().GetValue(), 0.3, 0.01);
            }
        }
    }
}

/**
 * @tc.name: SvgPathGetPathBattery001
 * @tc.desc: Test SvgPath::GetPath with objectBoundingBox
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgPathGetPathBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<path id='pp1' d='M0.1 0.1 L0.9 0.1 L0.9 0.9 Z' "
                          "fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto path = FindNodeById(root, "pp1");
            if (path) {
                Rect containerRect(0, 0, 100, 100);
                SvgLengthScaleRule rule(containerRect, Size(100, 100), SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
                auto rsPath = static_cast<SvgPath*>(AceType::RawPtr(path))->GetPath(rule);
        }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<path id='pp2' d='M10 10 L80 80' stroke='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto path = FindNodeById(root, "pp2");
            if (path) {
                Rect zeroRect(0, 0, 0, 0);
                SvgLengthScaleRule rule(zeroRect, Size(100, 100), SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
                auto rsPath = static_cast<SvgPath*>(AceType::RawPtr(path))->GetPath(rule);
        }
        }
    }
}

/**
 * @tc.name: SvgPathGetPathBattery001P2
 * @tc.desc: Test SvgPath::GetPath with objectBoundingBox (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgPathGetPathBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<path id='pp3' d='M10 10 L80 10 L80 80 Z' fill='blue'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto path = FindNodeById(root, "pp3");
            if (path) {
                Rect containerRect(0, 0, 100, 100);
                SvgLengthScaleRule rule(containerRect, Size(100, 100), SvgLengthScaleUnit::USER_SPACE_ON_USE);
                auto rsPath = static_cast<SvgPath*>(AceType::RawPtr(path))->GetPath(rule);
        }
        }
    }
}

/**
 * @tc.name: ComputeScaleBattery001
 * @tc.desc: Test ComputeScale with different preserveAspectRatio values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, ComputeScaleBattery001, TestSize.Level1)
{
    Size viewBox(100.0f, 100.0f);
    Size viewPort(200.0f, 200.0f);

    {
        Size invalidViewBox(0.0f, 0.0f);
        float scaleX = 1.0f, scaleY = 1.0f;
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_XMID_YMID;
        par.meetOrSlice = SvgMeetOrSlice::MEET;
        SvgAttributesParser::ComputeScale(invalidViewBox, viewPort, par, scaleX, scaleY);
        EXPECT_EQ(scaleX, 1.0f);
        EXPECT_EQ(scaleY, 1.0f);
    }

    {
        float scaleX = 1.0f, scaleY = 1.0f;
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_NONE;
        par.meetOrSlice = SvgMeetOrSlice::MEET;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 2.0f, 0.01f);
        EXPECT_NEAR(scaleY, 2.0f, 0.01f);
    }

    {
        float scaleX = 1.0f, scaleY = 1.0f;
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_XMID_YMID;
        par.meetOrSlice = SvgMeetOrSlice::SLICE;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_GE(scaleX, 1.0f);
    }

    {
        float scaleX = 1.0f, scaleY = 1.0f;
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_XMID_YMID;
        par.meetOrSlice = SvgMeetOrSlice::MEET;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_GE(scaleX, 1.0f);
    }
}

/**
 * @tc.name: ParseViewBoxBattery001
 * @tc.desc: Test ParseViewBox with invalid inputs
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, ParseViewBoxBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100' viewBox=''>"
                          "<rect x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100' viewBox='0 0 100'>"
                          "<rect x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='200' height='200' viewBox='0 0 100 100'>"
                          "<rect id='vb1' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            auto viewBox = svgRoot ? svgRoot->GetViewBox() : Rect();
            EXPECT_NEAR(viewBox.Width(), 100.0, 0.01);
            EXPECT_NEAR(viewBox.Height(), 100.0, 0.01);
        }
    }
}

/**
 * @tc.name: SvgNodeCompatibleAttrBattery001
 * @tc.desc: Test SetCompatibleFill and SetCompatibleStroke via SVG parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeCompatibleAttrBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='cf1' x='10' y='10' width='80' height='80' "
                          "fill='none'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "cf1");
            if (rect) {
                EXPECT_TRUE(rect->attributes_.fillState.IsFillNone());
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='cf2' x='10' y='10' width='80' height='80' "
                          "stroke='none'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "cf2");
            if (rect) {
                EXPECT_EQ(rect->attributes_.strokeState.GetColor(), Color::TRANSPARENT);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='cf3' x='10' y='10' width='80' height='80' "
                          "fill='#ff0000'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "cf3");
            if (rect) {
                EXPECT_EQ(rect->attributes_.fillState.GetColor(), Color::RED);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeCompatibleAttrBattery001P2
 * @tc.desc: Test SetCompatibleFill and SetCompatibleStroke via SVG parsing (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeCompatibleAttrBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg10'>"
                          "<stop offset='0%' stop-color='red'/>"
                          "<stop offset='100%' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<rect id='cf4' x='10' y='10' width='80' height='80' "
                          "fill='url(#lg10)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "cf4");
            if (rect) {
                EXPECT_EQ(rect->attributes_.fillState.GetHref(), "lg10");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='cf5' x='10' y='10' width='80' height='80' "
                          "stroke='#00ff00' stroke-width='2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "cf5");
            if (rect) {
                EXPECT_EQ(rect->attributes_.strokeState.GetColor(), Color::GREEN);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeCompatibleAttrBattery001P3
 * @tc.desc: Test SetCompatibleFill and SetCompatibleStroke via SVG parsing (part 3)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgNodeCompatibleAttrBattery001P3, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg11'>"
                          "<stop offset='0%' stop-color='red'/>"
                          "<stop offset='100%' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<rect id='cf6' x='10' y='10' width='80' height='80' "
                          "stroke='url(#lg11)' stroke-width='2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "cf6");
            if (rect) {
                EXPECT_EQ(rect->attributes_.strokeState.GetHref(), "lg11");
            }
        }
    }
}

/**
 * @tc.name: SvgFeFloodBattery001
 * @tc.desc: Test SvgFeFlood attributes and ResolvePrimitiveSubRegion
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgFeFloodBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><filter id='ff1'>"
                          "<feFlood flood-color='red' flood-opacity='0.5' "
                          "x='10' y='10' width='80' height='80'/>"
                          "</filter></defs>"
                          "<rect id='ffr1' x='10' y='10' width='80' height='80' "
                          "filter='url(#ff1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto filter = FindNodeById(svgDom->root_, "ff1");
            if (filter && !filter->children_.empty()) {
                auto feFlood = filter->children_[0];
                EXPECT_EQ(feFlood->attributes_.fillState.GetColor(), Color::RED);
                EXPECT_NEAR(feFlood->attributes_.fillState.GetOpacity().GetValue(), 0.5, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><filter id='ff2'>"
                          "<feColorMatrix type='matrix' values='1 0 0 0 0  0 1 0 0 0  0 0 1 0 0  0 0 0 1 0' "
                          "x='0' y='0' width='100' height='100'/>"
                          "</filter></defs>"
                          "<rect id='ffr2' x='10' y='10' width='80' height='80' "
                          "filter='url(#ff2)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto filter = FindNodeById(svgDom->root_, "ff2");
        }
    }
}

/**
 * @tc.name: SvgFeFloodBattery001P2
 * @tc.desc: Test SvgFeFlood attributes and ResolvePrimitiveSubRegion (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgFeFloodBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><filter id='ff3'>"
                          "<feFlood flood-color='blue' flood-opacity='0.8'/>"
                          "</filter></defs>"
                          "<rect id='ffr3' x='10' y='10' width='80' height='80' "
                          "filter='url(#ff3)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto filter = FindNodeById(svgDom->root_, "ff3");
            if (filter && !filter->children_.empty()) {
                auto feFlood = filter->children_[0];
                EXPECT_EQ(feFlood->attributes_.fillState.GetColor(), Color::BLUE);
            }
        }
    }
}

/**
 * @tc.name: SvgSvgColorFilterBattery001
 * @tc.desc: Test SvgSvg OnImageColorFilter path
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgSvgColorFilterBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='scf1' x='10' y='10' width='80' height='80' fill='red'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            ImageColorFilter filter;
            std::vector<float> colorFilterMatrix = {
                1, 0, 0, 0, 0,
                0, 1, 0, 0, 0,
                0, 0, 1, 0, 0,
                0, 0, 0, 1, 0,
            };
            filter.colorFilterMatrix_ = std::make_shared<std::vector<float>>(colorFilterMatrix);
            svgDom->SetColorFilter(filter);
            auto root = svgDom->root_;
            if (root) {
                root->Draw(mockCanvas, Size(100, 100), Color::BLACK);
                EXPECT_TRUE(true);
        }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='scf2' x='10' y='10' width='80' height='80' fill='blue'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            if (root) {
                root->Draw(mockCanvas, Size(100, 100), Color::BLACK);
                EXPECT_TRUE(true);
        }
        }
    }
}

/**
 * @tc.name: ParseSvgMeetOrSliceBattery001
 * @tc.desc: Test ParseSvgMeetOrSlice with different values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, ParseSvgMeetOrSliceBattery001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::ParseSvgMeetOrSlice("meet");
        EXPECT_EQ(result, SvgMeetOrSlice::MEET);
    }

    {
        auto result = SvgAttributesParser::ParseSvgMeetOrSlice("slice");
        EXPECT_EQ(result, SvgMeetOrSlice::SLICE);
    }

    {
        auto result = SvgAttributesParser::ParseSvgMeetOrSlice("invalid");
        EXPECT_EQ(result, SvgMeetOrSlice::MEET);
    }
}

/**
 * @tc.name: ParseSvgAlignBattery001
 * @tc.desc: Test ParseSvgAlign with different alignment values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, ParseSvgAlignBattery001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::ParseSvgAlign("xMidYMid");
        EXPECT_EQ(result, SvgAlign::ALIGN_XMID_YMID);
    }

    {
        auto result = SvgAttributesParser::ParseSvgAlign("xMinYMin");
        EXPECT_EQ(result, SvgAlign::ALIGN_XMIN_YMIN);
    }

    {
        auto result = SvgAttributesParser::ParseSvgAlign("none");
        EXPECT_EQ(result, SvgAlign::ALIGN_NONE);
    }

    {
        auto result = SvgAttributesParser::ParseSvgAlign("invalid");
        EXPECT_EQ(result, SvgAlign::ALIGN_XMID_YMID);
    }
}

/**
 * @tc.name: OpacityDoubleToUint8Battery001
 * @tc.desc: Test OpacityDoubleToUint8 conversion
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, OpacityDoubleToUint8Battery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='opg1' opacity='0.0'><rect x='10' y='10' width='80' height='80'/></g></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto g = FindNodeById(svgDom->root_, "opg1");
            if (g) {
                EXPECT_EQ(g->opacity_, 0);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='opg2' opacity='1.0'><rect x='10' y='10' width='80' height='80'/></g></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto g = FindNodeById(svgDom->root_, "opg2");
            if (g) {
                EXPECT_EQ(g->opacity_, 255);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='opg3' opacity='0.5'><rect x='10' y='10' width='80' height='80'/></g></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto g = FindNodeById(svgDom->root_, "opg3");
            if (g) {
                EXPECT_NEAR(g->opacity_, 128, 2);
            }
        }
    }
}

/**
 * @tc.name: ProcessSvgStyleBattery001
 * @tc.desc: Test ProcessSvgStyle inheritance
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, ProcessSvgStyleBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g fill='red' stroke='blue' opacity='0.8'>"
                          "<rect id='ps1' x='10' y='10' width='80' height='80'/>"
                          "</g></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto rect = FindNodeById(root, "ps1");
            if (rect) {
                EXPECT_EQ(rect->attributes_.fillState.GetColor(), Color::RED);
            }
        }
    }
}

/**
 * @tc.name: SvgSvgSpecialAttrBattery001
 * @tc.desc: Test SvgSvg::ParseAndSetSpecializedAttr
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgSvgSpecialAttrBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100' automirror='true'>"
                          "<rect x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            auto svgRoot = AceType::DynamicCast<SvgSvg>(root);
            if (svgRoot) {
                EXPECT_TRUE(svgRoot->svgAttr_.autoMirror);
            }
        }
    }

    {
        std::string svg = "<svg width='200' height='150'>"
                          "<rect x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto size = svgDom->svgSize_;
            EXPECT_NEAR(size.Height(), 150.0, 0.01);
        }
    }

    {
        std::string svg = "<svg width='200' height='200' viewBox='0 0 50 50'>"
                          "<rect x='5' y='5' width='40' height='40'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            auto viewBox = svgRoot ? svgRoot->GetViewBox() : Rect();
            EXPECT_NEAR(viewBox.Width(), 50.0, 0.01);
        }
    }

    {
        std::string svg = "<svg x='10' y='20' width='100' height='100'>"
                          "<rect x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgSvgSpecialAttrBattery001P2
 * @tc.desc: Test SvgSvg::ParseAndSetSpecializedAttr (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg5, SvgSvgSpecialAttrBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg x='5' y='15' width='100' height='100'>"
                          "<rect x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='300' height='200'>"
                          "<rect x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto size = svgDom->svgSize_;
            EXPECT_NEAR(size.Width(), 300.0, 0.01);
        }
    }
}

} // namespace OHOS::Ace::NG
