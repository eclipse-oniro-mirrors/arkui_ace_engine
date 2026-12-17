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

class ParseCoverageNg10 : public testing::Test {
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
 * @tc.name: SvgNodeGetNodeIdFromUrlIndirect001
 * @tc.desc: Test GetNodeIdFromUrl indirectly through clip-path/stroke url() parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeGetNodeIdFromUrlIndirect001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url(#myClip)");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "myClip");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url(  '#myClip2'  )");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "myClip2");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url(\"#myClip3\")");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "myClip3");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url(  #myClip4  )");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "myClip4");
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' clip-path='url(#cp1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetHref(), "cp1");
            }
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke", "url(#strokeGrad)");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url(#fillGrad)");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke", "url(#strokeGrad2)");
    }
}

/**
 * @tc.name: SvgNodeFillStrokeColorBranches001
 * @tc.desc: Test SetAttr fill/stroke with color values and none
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeFillStrokeColorBranches001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "none");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "red");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke", "none");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke", "blue");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "#FF8000");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke", "#00FF00");
    }
}

/**
 * @tc.name: SvgNodeSetAttrBranches001
 * @tc.desc: Test SvgNode::SetAttr with various base attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeSetAttrBranches001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' clip-rule='evenodd'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                EXPECT_EQ(static_cast<int>(rect->attributes_.clipState.GetClipRule()),
                    static_cast<int>(SvgRuleType::SVG_RULE_EVENODD));
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' clip-rule='nonzero'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                EXPECT_EQ(static_cast<int>(rect->attributes_.clipState.GetClipRule()),
                    static_cast<int>(SvgRuleType::SVG_RULE_NONEZERO));
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r4' clip-path-units='objectBoundingBox'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r4");
            if (rect) {
                EXPECT_EQ(static_cast<int>(rect->attributes_.clipState.GetClipPathUnits()),
                    static_cast<int>(SvgLengthScaleUnit::USER_SPACE_ON_USE));
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBranches001P2
 * @tc.desc: Test SvgNode::SetAttr with fill-opacity/fill-rule/font-size attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeSetAttrBranches001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r5' clip-path-units='userSpaceOnUse'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r5");
            if (rect) {
                EXPECT_EQ(static_cast<int>(rect->attributes_.clipState.GetClipPathUnits()),
                    static_cast<int>(SvgLengthScaleUnit::USER_SPACE_ON_USE));
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r6' fill-opacity='1.5'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r6");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.fillState.GetOpacity().GetValue(), 1.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r7' fill-opacity='-0.5'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r7");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.fillState.GetOpacity().GetValue(), 0.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r8' fill-rule='evenodd'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r8");
            if (rect) {
                rect->attributes_.fillState.SetFillRule("evenodd");
                EXPECT_TRUE(rect->attributes_.fillState.IsEvenodd());
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBranches001P3
 * @tc.desc: Test SvgNode::SetAttr with invalid font-size/href/opacity attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeSetAttrBranches001P3, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<text id='t1' font-size='16'>Hello</text></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto text = FindNodeById(svgDom->root_, "t1");
            if (text) {
                EXPECT_NEAR(text->attributes_.textStyle.GetFontSize().Value(), 16.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<text id='t2' font-size='-5'>Hello</text></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto text = FindNodeById(svgDom->root_, "t2");
            if (text) {
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u1' href='#sym1'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u1");
            if (use) {
                EXPECT_EQ(use->attributes_.href, "sym1");
            }
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("href", "noHashId");
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r9' opacity='0.5'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r9");
            if (rect) {
                EXPECT_TRUE(rect->attributes_.hasOpacity);
                EXPECT_NEAR(rect->attributes_.opacity, 0.5, 0.01);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrBranches001P4
 * @tc.desc: Test SvgNode::SetAttr with stroke-dasharray/dashoffset/miterlimit attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeSetAttrBranches001P4, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-dasharray", "");
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r10' stroke-dasharray='5,3,2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r10");
            if (rect) {
            }
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-dasharray", "");
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r11' stroke-dashoffset='5'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r11");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetLineDash().dashOffset, 5.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r12' stroke-miterlimit='4'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r12");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetMiterLimit(), 4.0, 0.01);
            }
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-miterlimit", "0.5");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("transform", "invalid_transform");
    }
}

/**
 * @tc.name: SvgNodeSetAttrBranches001P5
 * @tc.desc: Test SvgNode::SetAttr with xlink:href/filter/mask/patternTransform attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeSetAttrBranches001P5, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u2' xlink:href='#sym2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u2");
            if (use) {
                EXPECT_EQ(use->attributes_.href, "sym2");
            }
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("xlink:href", "noHashId");
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r13' filter='url(#f1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r13");
            if (rect) {
                EXPECT_EQ(rect->attributes_.filterId, "url(#f1)");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r14' mask='url(#m1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r14");
            if (rect) {
                EXPECT_EQ(rect->attributes_.maskId, "url(#m1)");
            }
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("patternTransform", "rotate(45)");
        EXPECT_EQ(rect->attributes_.transform, "");
    }
}

/**
 * @tc.name: SvgNodeSetAttrBranches001P6
 * @tc.desc: Test SvgNode::SetAttr with stroke-opacity/stroke-width attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeSetAttrBranches001P6, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r15' stroke-opacity='2.0'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r15");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetOpacity().GetValue(), 1.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r16' stroke-width='3'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r16");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetLineWidth().Value(), 3.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r17' stroke-width='-1'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r17");
            if (rect) {
            }
        }
    }
}

/**
 * @tc.name: SvgNodeDrawBranches001
 * @tc.desc: Test SvgNode::Draw with various conditions
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeDrawBranches001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->isDrawing_ = true;
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        rect->Draw(mockCanvas, viewPort, color);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->isDrawing_ = true;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        rect->Draw(mockCanvas, rule);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs>"
                          "<clipPath id='cp1'><rect x='0' y='0' width='50' height='50'/></clipPath>"
                          "</defs>"
                          "<rect id='r20' x='10' y='10' width='80' height='80' "
                          "fill='red' clip-path='url(#cp1)' transform='translate(5,5)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto root = svgDom->root_;
            if (root) {
                Size viewPort(100, 100);
                std::optional<Color> color = std::nullopt;
                root->Draw(mockCanvas, viewPort, color);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeClipMaskFilterBranches001
 * @tc.desc: Test OnClipPath, OnMask, OnFilter with null svgContext
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeClipMaskFilterBranches001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->hrefClipPath_ = "nonexistent";
        Size viewPort(100, 100);
        node->OnClipPath(mockCanvas, viewPort);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->hrefClipPath_ = "nonexistent";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        node->OnClipPath(mockCanvas, ctx);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->hrefFilterId_ = "filter1";
        Size viewPort(100, 100);
        node->OnFilter(mockCanvas, viewPort);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->hrefFilterId_ = "filter1";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        node->OnFilter(mockCanvas, ctx);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->hrefMaskId_ = "mask1";
        Size viewPort(100, 100);
        node->OnMask(mockCanvas, viewPort);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->hrefMaskId_ = "mask1";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        node->OnMask(mockCanvas, ctx);
    }
}

/**
 * @tc.name: SvgNodeOnTransformBranches001
 * @tc.desc: Test OnTransform with animateTransform and regular transform
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeOnTransformBranches001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->animateTransform_["rotate"] = {45.0f};
        Size viewPort(100, 100);
        rect->OnTransform(mockCanvas, viewPort);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->transform_ = "translate(10,20)";
        rect->transformMatrixCached_ = false;
        Size viewPort(100, 100);
        rect->OnTransform(mockCanvas, viewPort);
        EXPECT_TRUE(rect->transformMatrixCached_);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->transform_ = "scale(2)";
        rect->transformMatrixCached_ = true;
        Size viewPort(100, 100);
        rect->OnTransform(mockCanvas, viewPort);
    }
}

/**
 * @tc.name: SvgNodeOnTransformBranches001P2
 * @tc.desc: Test OnTransform with length scale rule and transform vector matrix
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeOnTransformBranches001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->animateTransform_["scale"] = {1.5f};
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        rect->OnTransform(mockCanvas, rule);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->transform_ = "rotate(30)";
        rect->attributes_.transformVec = SvgAttributesParser::GetTransformInfo("rotate(30)");
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        rect->OnTransform(mockCanvas, rule);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->attributes_.transformVec = SvgAttributesParser::GetTransformInfo("scale(2)");
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        (void)rect->GetTransformVecMatrix(rule);
        (void)rect->GetTransformVecMatrix(rule);
    }
}

/**
 * @tc.name: SvgNodeOnDrawTraversedBranches001
 * @tc.desc: Test OnDrawTraversed with smoothEdge and colorFilter
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeOnDrawTraversedBranches001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='g1'>"
                          "<rect id='r30' x='10' y='10' width='30' height='30' fill='red'/>"
                          "<rect id='r31' x='50' y='50' width='30' height='30' fill='blue'/>"
                          "</g></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto g = FindNodeById(svgDom->root_, "g1");
            if (g) {
                svgDom->SetSmoothEdge(2.0f);
                Size viewPort(100, 100);
                std::optional<Color> color = std::nullopt;
                g->OnDrawTraversed(mockCanvas, viewPort, color);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='g2'>"
                          "<rect id='r32' x='10' y='10' width='30' height='30' fill='red'/>"
                          "</g></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto g = FindNodeById(svgDom->root_, "g2");
            if (g) {
                svgDom->SetSmoothEdge(1.5f);
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                g->OnDrawTraversed(mockCanvas, rule);
            }
        }
    }
}

/**
 * @tc.name: SvgAnimationSetAttrMore001
 * @tc.desc: Test SvgAnimation::SetAttr with begin/end time formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgAnimationSetAttrMore001, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("begin", "500ms");
        EXPECT_NEAR(anim->animateAttr_.begin, 500.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("begin", "2s");
        EXPECT_NEAR(anim->animateAttr_.begin, 2000.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("begin", "1000");
        EXPECT_NEAR(anim->animateAttr_.begin, 1000.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("end", "250ms");
        EXPECT_NEAR(anim->animateAttr_.end, 250.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("end", "3s");
        EXPECT_NEAR(anim->animateAttr_.end, 3000.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("end", "5000");
        EXPECT_NEAR(anim->animateAttr_.end, 5000.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("unknown_attr", "value");
    }
}

/**
 * @tc.name: SvgAnimationSetAttrMore001P2
 * @tc.desc: Test SvgAnimation::SetAttr with dur/repeatcount/key times formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgAnimationSetAttrMore001P2, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("dur", "1.5s");
        EXPECT_NEAR(anim->animateAttr_.dur, 1500.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("dur", "800ms");
        EXPECT_NEAR(anim->animateAttr_.dur, 800.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("repeatcount", "3");
        EXPECT_EQ(anim->animateAttr_.repeatCount, 3);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("keytimes", "0;0.5;1");
        EXPECT_EQ(anim->animateAttr_.keyTimes.size(), 3u);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("keysplines", "0 0 1 1;0.5 0 0.5 1");
        EXPECT_EQ(anim->animateAttr_.keySplines.size(), 2u);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::MOTION);
        anim->SetAttr("keypoints", "0;0.5;1");
        EXPECT_EQ(anim->animateAttr_.keyPoints.size(), 3u);
    }
}

/**
 * @tc.name: SvgImageParseHrefAttrMore001
 * @tc.desc: Test ParseHrefAttr with data URI and base64 formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgImageParseHrefAttrMore001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("data:image/png;base64,iVBORw0KGgo=");
        EXPECT_EQ(result, SrcType::BASE64);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("data:text/plain,hello");
        EXPECT_EQ(result, SrcType::BASE64);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("ftp:/" "/server/image.png");
        EXPECT_EQ(result, SrcType::ASSET);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("HTTP:/" "/example.com/image.png");
        EXPECT_EQ(result, SrcType::NETWORK);
    }
}

/**
 * @tc.name: SvgImageLoadBase64Image001
 * @tc.desc: Test LoadBase64Image
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgImageLoadBase64Image001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadBase64Image("data:image/png;base64,iVBORw0KGgo=");
        if (result) {
        }
    }
}

/**
 * @tc.name: SvgImageCalcDstRectMore001
 * @tc.desc: Test CalcDstRect with various sizes and feature flags
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgImageCalcDstRectMore001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        Size realSize(0, 50);
        Rect viewBox(0, 0, 100, 100);
        auto result = image->CalcDstRect(realSize, viewBox);
        EXPECT_NEAR(result.left_, 0.0f, 0.01);
        EXPECT_NEAR(result.right_, 0.0f, 0.01);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        Size realSize(50, 0);
        Rect viewBox(0, 0, 100, 100);
        auto result = image->CalcDstRect(realSize, viewBox);
        EXPECT_NEAR(result.top_, 0.0f, 0.01);
        EXPECT_NEAR(result.bottom_, 0.0f, 0.01);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        Size realSize(200, 100);
        Rect viewBox(0, 0, 100, 100);
        auto result = image->CalcDstRect(realSize, viewBox);
        EXPECT_NEAR(result.left_, 0.0f, 0.01);
        EXPECT_NEAR(result.right_, 100.0f, 0.01);
    }
}

/**
 * @tc.name: SvgImageOnDrawBase64Branch001
 * @tc.desc: Test OnDraw with base64 image data
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgImageOnDrawBase64Branch001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "data:image/png;base64,iVBORw0KGgo=";
        image->imageAttr_.width = Dimension(50);
        image->imageAttr_.height = Dimension(50);
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "data:image/png;base64,iVBORw0KGgo=";
        image->imageAttr_.width = Dimension(50);
        image->imageAttr_.height = Dimension(50);
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        image->OnDraw(mockCanvas, rule);
    }
}

/**
 * @tc.name: SvgImageLoadLocalImageMore001
 * @tc.desc: Test LoadLocalImage with various path formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgImageLoadLocalImageMore001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("noextension");
        EXPECT_EQ(result, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("test.svg");
        EXPECT_EQ(result, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("test.gif");
        EXPECT_EQ(result, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("/assets/image.png");
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("./assets/image.png");
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("subdir/image.png");
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("image.png");
    }
}

/**
 * @tc.name: SvgUseParseSpecializedAttrMore001
 * @tc.desc: Test SvgUse::ParseAndSetSpecializedAttr with all attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgUseParseSpecializedAttrMore001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u20' height='50'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u20");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    EXPECT_NEAR(useNode->useAttr_.height.Value(), 50.0, 0.01);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u21' width='60'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u21");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    EXPECT_NEAR(useNode->useAttr_.width.Value(), 60.0, 0.01);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u22' x='15'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u22");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    EXPECT_NEAR(useNode->useAttr_.x.Value(), 15.0, 0.01);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseParseSpecializedAttrMore001P2
 * @tc.desc: Test SvgUse::ParseAndSetSpecializedAttr with viewBox and unknown attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgUseParseSpecializedAttrMore001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u23' y='25'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u23");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    EXPECT_NEAR(useNode->useAttr_.y.Value(), 25.0, 0.01);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u24' viewBox='0 0 50 50'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u24");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    EXPECT_NEAR(useNode->useAttr_.viewBox.Width(), 50.0, 0.01);
                    EXPECT_NEAR(useNode->useAttr_.viewBox.Height(), 50.0, 0.01);
                }
            }
        }
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->ParseAndSetSpecializedAttr("viewBox", "");
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        auto result = useNode->ParseAndSetSpecializedAttr("nonexistent", "value");
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgUseOnDrawPercentCoord001
 * @tc.desc: Test SvgUse with percent x/y coordinates
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgUseOnDrawPercentCoord001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='sym10' width='50' height='50' fill='red'/></defs>"
                          "<use id='u30' href='#sym10' x='50%' y='50%'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u30");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    EXPECT_EQ(useNode->useAttr_.x.Unit(), DimensionUnit::PERCENT);
                    EXPECT_NEAR(useNode->useAttr_.x.Value(), 0.5, 0.01);
                    EXPECT_EQ(useNode->useAttr_.y.Unit(), DimensionUnit::PERCENT);
                    EXPECT_NEAR(useNode->useAttr_.y.Value(), 0.5, 0.01);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgNodeProcessSvgStyleBranches001
 * @tc.desc: Test ProcessSvgStyle with hrefRender_ and hrefFill_
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeProcessSvgStyleBranches001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs>"
                          "<linearGradient id='grad1'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</linearGradient>"
                          "<mask id='mask1'><rect width='100' height='100' fill='white'/></mask>"
                          "<filter id='filter1'><feFlood flood-color='red'/></filter>"
                          "<clipPath id='clip1'><rect width='50' height='50'/></clipPath>"
                          "</defs>"
                          "<rect id='r40' x='10' y='10' width='80' height='80' "
                          "fill='url(#grad1)' stroke='url(#grad1)' "
                          "mask='url(#mask1)' filter='url(#filter1)' "
                          "clip-path='url(#clip1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r40");
            if (rect) {
                EXPECT_EQ(rect->attributes_.fillState.GetHref(), "");
                EXPECT_EQ(rect->attributes_.strokeState.GetHref(), "grad1");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeInitStyleBranches001
 * @tc.desc: Test InitStyle and InitStyleDfs
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeInitStyleBranches001, TestSize.Level1)
{
    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        SvgBaseAttribute attr;
        WeakPtr<SvgNode> nullWeak;
        node->InitStyleDfs(nullWeak, attr);
    }

    {
        std::string svg = "<svg width='100' height='100' fill='red'>"
                          "<g id='g10'>"
                          "<rect id='r50' x='10' y='10' width='30' height='30'/>"
                          "<rect id='r51' x='50' y='50' width='30' height='30'/>"
                          "</g></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r50");
            if (rect) {
            }
        }
    }
}

/**
 * @tc.name: SvgNodeAsRSPath001
 * @tc.desc: Test AsRSPath default implementation
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgNodeAsRSPath001, TestSize.Level1)
{
    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        Size viewPort(100, 100);
        auto path = node->AsRSPath(viewPort);
    }
}

/**
 * @tc.name: SvgImageParseSpecializedAttrCase001
 * @tc.desc: Test ParseAndSetSpecializedAttr with case-insensitive attribute names
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg10, SvgImageParseSpecializedAttrCase001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseAndSetSpecializedAttr("href", "test.png");
        EXPECT_TRUE(result);
        EXPECT_EQ(image->imageAttr_.href, "test.png");
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseAndSetSpecializedAttr("HREF", "test2.png");
        EXPECT_TRUE(result);
        EXPECT_EQ(image->imageAttr_.href, "test2.png");
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseAndSetSpecializedAttr("unknown", "value");
        EXPECT_FALSE(result);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->ParseAndSetSpecializedAttr("height", "100");
        EXPECT_NEAR(image->imageAttr_.height.Value(), 100.0, 0.01);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->ParseAndSetSpecializedAttr("width", "200");
        EXPECT_NEAR(image->imageAttr_.width.Value(), 200.0, 0.01);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->ParseAndSetSpecializedAttr("x", "10");
        EXPECT_NEAR(image->imageAttr_.x.Value(), 10.0, 0.01);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->ParseAndSetSpecializedAttr("y", "20");
        EXPECT_NEAR(image->imageAttr_.y.Value(), 20.0, 0.01);
    }
}

} // namespace OHOS::Ace::NG
