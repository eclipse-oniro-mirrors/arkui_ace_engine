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

} // namespace

class ParseCoverageNg3 : public testing::Test {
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
 * @tc.name: SvgSvgParseAttrsBattery001
 * @tc.desc: Test SvgSvg ParsePreserveAspectRatio and ParseViewBox with various inputs
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgSvgParseAttrsBattery001, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" preserveAspectRatio=\"\" "
            "xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            EXPECT_NE(svgRoot, nullptr);
            if (svgRoot) {
                auto par = svgRoot->GetPreserveAspectRatio();
                EXPECT_EQ(par.svgAlign, SvgAlign::ALIGN_XMID_YMID);
                EXPECT_EQ(par.meetOrSlice, SvgMeetOrSlice::MEET);
            }
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" preserveAspectRatio=\"xMinYMin meet\" "
            "xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            EXPECT_NE(svgRoot, nullptr);
            if (svgRoot) {
                auto par = svgRoot->GetPreserveAspectRatio();
                EXPECT_EQ(par.svgAlign, SvgAlign::ALIGN_XMIN_YMIN);
                EXPECT_EQ(par.meetOrSlice, SvgMeetOrSlice::MEET);
            }
        }
    }
}

/**
 * @tc.name: SvgSvgParseAttrsBattery001P2
 * @tc.desc: Test SvgSvg ParsePreserveAspectRatio and ParseViewBox with various inputs (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgSvgParseAttrsBattery001P2, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" preserveAspectRatio=\"xMidYMid slice\" "
            "xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"blue\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            EXPECT_NE(svgRoot, nullptr);
            if (svgRoot) {
                auto par = svgRoot->GetPreserveAspectRatio();
                EXPECT_EQ(par.svgAlign, SvgAlign::ALIGN_XMID_YMID);
                EXPECT_EQ(par.meetOrSlice, SvgMeetOrSlice::SLICE);
            }
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" viewBox=\"\" "
            "xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"green\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            EXPECT_NE(svgRoot, nullptr);
            if (svgRoot) {
                auto viewBox = svgRoot->GetViewBox();
                EXPECT_EQ(viewBox.Width(), 0.0);
                EXPECT_EQ(viewBox.Height(), 0.0);
            }
        }
    }
}

/**
 * @tc.name: SvgSvgParseAttrsBattery001P3
 * @tc.desc: Test SvgSvg ParsePreserveAspectRatio and ParseViewBox with various inputs (part 3)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgSvgParseAttrsBattery001P3, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" viewBox=\"0 0 100\" "
            "xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"yellow\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            EXPECT_NE(svgRoot, nullptr);
            if (svgRoot) {
                auto viewBox = svgRoot->GetViewBox();
                EXPECT_EQ(viewBox.Width(), 0.0);
                EXPECT_EQ(viewBox.Height(), 0.0);
            }
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" viewBox=\"0 0 100 100\" "
            "xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"cyan\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            EXPECT_NE(svgRoot, nullptr);
            if (svgRoot) {
                auto viewBox = svgRoot->GetViewBox();
                EXPECT_EQ(viewBox.Width(), 100.0);
                EXPECT_EQ(viewBox.Height(), 100.0);
            }
        }
    }
}

/**
 * @tc.name: SvgSvgAsPathBattery001
 * @tc.desc: Test SvgSvg::AsPath with children and depth guard
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgSvgAsPathBattery001, TestSize.Level1)
{
    const std::string svgWithNestedSvg =
        "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
        "<rect x=\"10\" y=\"10\" width=\"50\" height=\"50\" fill=\"red\" />"
        "<circle cx=\"80\" cy=\"80\" r=\"30\" fill=\"blue\" />"
        "</svg>";

    {
        auto svgDom = ParseSvgDom(svgWithNestedSvg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            EXPECT_NE(svgRoot, nullptr);
            if (svgRoot) {
                auto path = svgRoot->AsPath(Size(200.0f, 200.0f));
            }
        }
    }

    {
        auto svgDom = ParseSvgDom(svgWithNestedSvg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            EXPECT_NE(svgRoot, nullptr);
            if (svgRoot) {
                SvgLengthScaleRule rule(Rect(), Size(200.0f, 200.0f), SvgLengthScaleUnit::USER_SPACE_ON_USE);
                auto path = svgRoot->AsPath(rule);
            }
        }
    }
}

/**
 * @tc.name: SvgGAsPathBattery001
 * @tc.desc: Test SvgG::AsPath with children and depth guard
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGAsPathBattery001, TestSize.Level1)
{
    const std::string svgWithG =
        "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
        "<g>"
        "<rect x=\"10\" y=\"10\" width=\"50\" height=\"50\" fill=\"red\" />"
        "<circle cx=\"80\" cy=\"80\" r=\"30\" fill=\"blue\" />"
        "</g>"
        "</svg>";

    {
        auto svgDom = ParseSvgDom(svgWithG);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            RefPtr<SvgNode> gNode;
            for (const auto& child : svgDom->root_->children_) {
                auto gGroup = AceType::DynamicCast<SvgG>(child);
                if (gGroup) {
                    gNode = child;
                    break;
                }
            }
            if (gNode) {
                auto gGroup = AceType::DynamicCast<SvgG>(gNode);
                if (gGroup) {
                    auto path = gGroup->AsPath(Size(200.0f, 200.0f));
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGAsPathBattery001P2
 * @tc.desc: Test SvgG::AsPath with children and depth guard (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGAsPathBattery001P2, TestSize.Level1)
{
    const std::string svgWithG =
        "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
        "<g>"
        "<rect x=\"10\" y=\"10\" width=\"50\" height=\"50\" fill=\"red\" />"
        "<circle cx=\"80\" cy=\"80\" r=\"30\" fill=\"blue\" />"
        "</g>"
        "</svg>";

    {
        auto svgDom = ParseSvgDom(svgWithG);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            RefPtr<SvgNode> gNode;
            for (const auto& child : svgDom->root_->children_) {
                auto gGroup = AceType::DynamicCast<SvgG>(child);
                if (gGroup) {
                    gNode = child;
                    break;
                }
            }
            if (gNode) {
                auto gGroup = AceType::DynamicCast<SvgG>(gNode);
                if (gGroup) {
                    SvgLengthScaleRule rule(Rect(), Size(200.0f, 200.0f), SvgLengthScaleUnit::USER_SPACE_ON_USE);
                    auto path1 = gGroup->AsPath(rule);
                    auto path2 = gGroup->AsPath(rule);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgPolygonAsPathBattery001
 * @tc.desc: Test SvgPolygon::AsPath with fill-rule and clip-rule evenodd
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgPolygonAsPathBattery001, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<polygon points=\"50,50 150,50 100,150\" fill=\"red\" fill-rule=\"evenodd\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            MockCanvas mockCanvas;
            ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<clipPath id=\"clip1\">"
            "<polygon points=\"10,10 190,10 100,190\" clip-rule=\"evenodd\" />"
            "</clipPath>"
            "</defs>"
            "<rect x=\"0\" y=\"0\" width=\"200\" height=\"200\" fill=\"blue\" clip-path=\"url(#clip1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            MockCanvas mockCanvas;
            ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, ClipPath(testing::_, testing::_, testing::_)).WillByDefault(testing::Return());
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgPolygonAsPathBattery001P2
 * @tc.desc: Test SvgPolygon::AsPath with fill-rule and clip-rule evenodd (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgPolygonAsPathBattery001P2, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<polyline points=\"10,10 50,50 90,10 130,50\" fill=\"none\" stroke=\"green\" stroke-width=\"2\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            MockCanvas mockCanvas;
            ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgFeColorMatrixBattery001
 * @tc.desc: Test SvgFeColorMatrix with invalid float values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgFeColorMatrixBattery001, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<filter id=\"filter1\">"
            "<feColorMatrix type=\"hueRotate\" values=\"1e999\" />"
            "</filter>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\" filter=\"url(#filter1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            MockCanvas mockCanvas;
            ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgFeColorMatrixBattery001P2
 * @tc.desc: Test SvgFeColorMatrix with invalid float values (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgFeColorMatrixBattery001P2, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<filter id=\"filter2\">"
            "<feColorMatrix type=\"hueRotate\" values=\"abc\" />"
            "</filter>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"blue\" filter=\"url(#filter2)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            MockCanvas mockCanvas;
            ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgFeColorMatrixBattery001P3
 * @tc.desc: Test SvgFeColorMatrix with invalid float values (part 3)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgFeColorMatrixBattery001P3, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<filter id=\"filter3\">"
            "<feColorMatrix type=\"saturate\" values=\"xyz\" />"
            "</filter>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"green\" filter=\"url(#filter3)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            MockCanvas mockCanvas;
            ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgFeColorMatrixBattery001P4
 * @tc.desc: Test SvgFeColorMatrix with invalid float values (part 4)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgFeColorMatrixBattery001P4, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<filter id=\"filter4\">"
            "<feColorMatrix type=\"matrix\" "
            "values=\"1 0 0 0 0  0 1 0 0 0  0 0 1 0 0  0 0 0 1 0\" />"
            "</filter>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\" filter=\"url(#filter4)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            MockCanvas mockCanvas;
            ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgFeColorMatrixBattery001P5
 * @tc.desc: Test SvgFeColorMatrix with invalid float values (part 5)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgFeColorMatrixBattery001P5, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<filter id=\"filter5\">"
            "<feColorMatrix type=\"luminanceToAlpha\" />"
            "</filter>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\" filter=\"url(#filter5)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            MockCanvas mockCanvas;
            ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
            ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicOnDrawBattery001
 * @tc.desc: Test SvgGraphic::OnDraw with various fill/stroke configurations
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicOnDrawBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\" stroke=\"blue\" stroke-width=\"3\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<circle cx=\"100\" cy=\"100\" r=\"50\" fill=\"green\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicOnDrawBattery001P2
 * @tc.desc: Test SvgGraphic::OnDraw with various fill/stroke configurations (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicOnDrawBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"none\" stroke=\"black\" stroke-width=\"2\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<polygon points=\"\" fill=\"red\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicSetBrushColorBattery001
 * @tc.desc: Test SvgGraphic::SetBrushColor with various color configurations
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicSetBrushColorBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"blue\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->SetFillColor(Color::RED);
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), Color::RED);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"none\" stroke=\"black\" stroke-width=\"1\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), Color::GREEN);
        }
    }
}

/**
 * @tc.name: SvgGraphicUpdateFillStyleBattery001
 * @tc.desc: Test SvgGraphic::UpdateFillStyle with gradient and href configurations
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicUpdateFillStyleBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<linearGradient id=\"grad1\" x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"0%\">"
            "<stop offset=\"0%\" style=\"stop-color:red;stop-opacity:1\" />"
            "<stop offset=\"100%\" style=\"stop-color:blue;stop-opacity:1\" />"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#grad1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"transparent\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicUpdateFillStyleBattery001P2
 * @tc.desc: Test SvgGraphic::UpdateFillStyle with gradient and href configurations (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicUpdateFillStyleBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<radialGradient id=\"rgrad1\" cx=\"50%\" cy=\"50%\" r=\"50%\">"
            "<stop offset=\"0%\" style=\"stop-color:red;stop-opacity:1\" />"
            "<stop offset=\"100%\" style=\"stop-color:blue;stop-opacity:1\" />"
            "</radialGradient>"
            "</defs>"
            "<circle cx=\"100\" cy=\"100\" r=\"80\" fill=\"url(#rgrad1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicGradientBattery001
 * @tc.desc: Test SvgGraphic gradient setting with various configurations
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicGradientBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<linearGradient id=\"lg1\" x1=\"0\" y1=\"0\" x2=\"0\" y2=\"0\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#lg1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<linearGradient id=\"lg2\" x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"100%\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#lg2)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicGradientBattery001P2
 * @tc.desc: Test SvgGraphic gradient setting with various configurations (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicGradientBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<radialGradient id=\"rg1\" cx=\"50%\" cy=\"50%\" r=\"50%\" fx=\"50%\" fy=\"50%\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</radialGradient>"
            "</defs>"
            "<circle cx=\"100\" cy=\"100\" r=\"80\" fill=\"url(#rg1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<radialGradient id=\"rg2\" cx=\"50%\" cy=\"50%\" r=\"50%\" fx=\"30%\" fy=\"30%\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</radialGradient>"
            "</defs>"
            "<circle cx=\"100\" cy=\"100\" r=\"80\" fill=\"url(#rg2)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicGradientBattery001P3
 * @tc.desc: Test SvgGraphic gradient setting with various configurations (part 3)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicGradientBattery001P3, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<radialGradient id=\"rg3\" cx=\"40\" cy=\"40\" r=\"60\" fx=\"30\" fy=\"30\">"
            "<stop offset=\"0%\" stop-color=\"yellow\" />"
            "<stop offset=\"100%\" stop-color=\"green\" />"
            "</radialGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"180\" height=\"180\" fill=\"url(#rg3)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicUpdateGradientBattery001
 * @tc.desc: Test UpdateFillGradient and UpdateStrokeGradient with linear and radial types
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicUpdateGradientBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<linearGradient id=\"flg1\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#flg1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<radialGradient id=\"frg1\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</radialGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#frg1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicUpdateGradientBattery001P2
 * @tc.desc: Test UpdateFillGradient and UpdateStrokeGradient with linear and radial types (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicUpdateGradientBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<linearGradient id=\"slg1\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"none\" "
            "stroke=\"url(#slg1)\" stroke-width=\"5\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<radialGradient id=\"srg1\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</radialGradient>"
            "</defs>"
            "<circle cx=\"100\" cy=\"100\" r=\"80\" fill=\"none\" "
            "stroke=\"url(#srg1)\" stroke-width=\"5\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicSetGradientFillStyleBattery001
 * @tc.desc: Test SetGradientFillStyle with radial gradient center/focal configurations
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicSetGradientFillStyleBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<radialGradient id=\"rg_cf1\" cx=\"50%\" cy=\"50%\" r=\"50%\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</radialGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#rg_cf1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<radialGradient id=\"rg_cf2\" cx=\"50%\" cy=\"50%\" r=\"50%\" fx=\"25%\" fy=\"25%\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</radialGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#rg_cf2)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicSetStrokeGradientStyleBattery001
 * @tc.desc: Test SetStrokeGradientStyle with linear and radial stroke gradients
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicSetStrokeGradientStyleBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<linearGradient id=\"slg2\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"none\" "
            "stroke=\"url(#slg2)\" stroke-width=\"4\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<radialGradient id=\"srg2\" cx=\"50%\" cy=\"50%\" r=\"50%\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</radialGradient>"
            "</defs>"
            "<circle cx=\"100\" cy=\"100\" r=\"80\" fill=\"none\" "
            "stroke=\"url(#srg2)\" stroke-width=\"4\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicSetStrokeGradientStyleBattery001P2
 * @tc.desc: Test SetStrokeGradientStyle with linear and radial stroke gradients (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicSetStrokeGradientStyleBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<radialGradient id=\"srg3\" cx=\"50%\" cy=\"50%\" r=\"50%\" fx=\"20%\" fy=\"20%\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</radialGradient>"
            "</defs>"
            "<circle cx=\"100\" cy=\"100\" r=\"80\" fill=\"none\" "
            "stroke=\"url(#srg3)\" stroke-width=\"4\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicAddColorFilterEffectBattery001
 * @tc.desc: Test AddColorFilterEffect with various color filter configurations
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicAddColorFilterEffectBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\" stroke=\"blue\" stroke-width=\"2\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<filter id=\"cf1\">"
            "<feColorMatrix type=\"matrix\" "
            "values=\"0.33 0.33 0.33 0 0  0.33 0.33 0.33 0 0  0.33 0.33 0.33 0 0  0 0 0 1 0\" />"
            "</filter>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\" "
            "stroke=\"blue\" stroke-width=\"2\" filter=\"url(#cf1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicUpdateColorFilterBattery001
 * @tc.desc: Test UpdateColorFilter with various color filter configurations
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicUpdateColorFilterBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<filter id=\"cf2\">"
            "<feGaussianBlur stdDeviation=\"2\" />"
            "</filter>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\" "
            "stroke=\"black\" stroke-width=\"3\" filter=\"url(#cf2)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"none\" "
            "stroke=\"green\" stroke-width=\"5\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGroupAsPathComprehensive001
 * @tc.desc: Test AsPath through clip-path referencing g and svg elements
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGroupAsPathComprehensive001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, ClipPath(testing::_, testing::_, testing::_)).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<clipPath id=\"clip_g\">"
            "<g>"
            "<rect x=\"20\" y=\"20\" width=\"60\" height=\"60\" />"
            "<circle cx=\"100\" cy=\"100\" r=\"40\" />"
            "</g>"
            "</clipPath>"
            "</defs>"
            "<rect x=\"0\" y=\"0\" width=\"200\" height=\"200\" fill=\"red\" clip-path=\"url(#clip_g)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<clipPath id=\"clip_g2\">"
            "<g>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" />"
            "</g>"
            "</clipPath>"
            "</defs>"
            "<circle cx=\"100\" cy=\"100\" r=\"90\" fill=\"blue\" clip-path=\"url(#clip_g2)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicGetHrefTypeBattery001
 * @tc.desc: Test GetHrefType with pattern, linear gradient, and radial gradient references
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicGetHrefTypeBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<pattern id=\"pat1\" x=\"0\" y=\"0\" width=\"20\" height=\"20\" patternUnits=\"userSpaceOnUse\">"
            "<rect x=\"0\" y=\"0\" width=\"10\" height=\"10\" fill=\"red\" />"
            "</pattern>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#pat1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<linearGradient id=\"lg_href\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#lg_href)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicGetHrefTypeBattery001P2
 * @tc.desc: Test GetHrefType with pattern, linear gradient, and radial gradient references (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg3, SvgGraphicGetHrefTypeBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
            ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DrawPath(testing::_)).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Save()).WillByDefault(testing::Return());
    ON_CALL(mockCanvas, Restore()).WillByDefault(testing::Return());

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<radialGradient id=\"rg_href\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</radialGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#rg_href)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

} // namespace OHOS::Ace::NG
