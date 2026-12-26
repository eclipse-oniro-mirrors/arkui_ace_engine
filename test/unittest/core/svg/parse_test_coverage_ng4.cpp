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

class ParseCoverageNg4 : public testing::Test {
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
 * @tc.name: SvgNodeUrlRefParsingBattery001
 * @tc.desc: Test GetNodeIdFromUrl with various url() formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgNodeUrlRefParsingBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<linearGradient id=\"grad1\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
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
            "<defs>"
            "<linearGradient id=\"grad2\">"
            "<stop offset=\"0%\" stop-color=\"green\" />"
            "<stop offset=\"100%\" stop-color=\"yellow\" />"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url( '#grad2' )\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgNodeUrlRefParsingBattery001P2
 * @tc.desc: Test GetNodeIdFromUrl with various url() formats (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgNodeUrlRefParsingBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<radialGradient id=\"rgrad1\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</radialGradient>"
            "</defs>"
            "<circle cx=\"100\" cy=\"100\" r=\"50\" fill='url( \"#rgrad1\" )' />"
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
            "<linearGradient id=\"sgrad1\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"none\""
            " stroke=\"url(#sgrad1)\" stroke-width=\"5\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgNodeUrlRefParsingBattery001P3
 * @tc.desc: Test GetNodeIdFromUrl with various url() formats (part 3)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgNodeUrlRefParsingBattery001P3, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<clipPath id=\"clip1\">"
            "<rect x=\"20\" y=\"20\" width=\"160\" height=\"160\" />"
            "</clipPath>"
            "</defs>"
            "<rect x=\"0\" y=\"0\" width=\"200\" height=\"200\" fill=\"red\""
            " clip-path=\"url(#clip1)\" />"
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
            "<filter id=\"filter1\">"
            "<feColorMatrix type=\"saturate\" values=\"0.5\" />"
            "</filter>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\""
            " filter=\"url(#filter1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrFillStrokeBattery001
 * @tc.desc: Test SvgNode SetAttribute for fill/stroke with various values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgNodeSetAttrFillStrokeBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"none\""
            " stroke=\"black\" stroke-width=\"2\" />"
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
            "<defs><linearGradient id=\"fg1\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</linearGradient></defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#fg1)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrFillStrokeBattery001P2
 * @tc.desc: Test SvgNode SetAttribute for fill/stroke with various values (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgNodeSetAttrFillStrokeBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"blue\" stroke=\"none\" />"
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
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"none\""
            " stroke=\"green\" stroke-width=\"3\" />"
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
            "<defs><linearGradient id=\"sg1\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"yellow\" />"
            "</linearGradient></defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"none\""
            " stroke=\"url(#sg1)\" stroke-width=\"5\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicUpdateStrokeStyleBattery001
 * @tc.desc: Test SvgGraphic::UpdateStrokeStyle with various stroke configurations
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgGraphicUpdateStrokeStyleBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\""
            " stroke=\"transparent\" stroke-width=\"2\" />"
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
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\""
            " stroke=\"blue\" stroke-width=\"0\" />"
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
            "<defs><linearGradient id=\"stg1\">"
            "<stop offset=\"0%\" stop-color=\"red\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</linearGradient></defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"none\""
            " stroke=\"url(#stg1)\" stroke-width=\"5\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicUpdateStrokeStyleBattery001P2
 * @tc.desc: Test SvgGraphic::UpdateStrokeStyle with various stroke configurations (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgGraphicUpdateStrokeStyleBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<line x1=\"10\" y1=\"10\" x2=\"190\" y2=\"190\""
            " stroke=\"black\" stroke-width=\"5\" stroke-linecap=\"round\" />"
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
            "<line x1=\"10\" y1=\"50\" x2=\"190\" y2=\"50\""
            " stroke=\"black\" stroke-width=\"5\" stroke-linecap=\"square\" />"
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
            "<polyline points=\"10,10 100,100 190,10\""
            " fill=\"none\" stroke=\"black\" stroke-width=\"5\" stroke-linejoin=\"round\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicUpdateStrokeStyleBattery001P3
 * @tc.desc: Test SvgGraphic::UpdateStrokeStyle with various stroke configurations (part 3)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgGraphicUpdateStrokeStyleBattery001P3, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<polyline points=\"10,10 100,100 190,10\""
            " fill=\"none\" stroke=\"black\" stroke-width=\"5\" stroke-linejoin=\"bevel\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicCoordContextBattery001
 * @tc.desc: Test SvgCoordinateSystemContext with fill/stroke type checks
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgGraphicCoordContextBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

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
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"blue\""
            " stroke=\"red\" stroke-width=\"3\" />"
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
            "<circle cx=\"100\" cy=\"100\" r=\"50\" fill=\"none\""
            " stroke=\"green\" stroke-width=\"2\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgAttrsParserColorDimensionBattery001
 * @tc.desc: Test ParseColor with RGBA magic color and StringToDimensionWithUnitSvg with units
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgAttrsParserColorDimensionBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"crimson\" />"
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
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"#FF5733\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }

    {
        const std::string svg =
            "<svg width=\"100%\" height=\"100%\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"5%\" y=\"5%\" width=\"90%\" height=\"90%\" fill=\"red\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        const std::string svg =
            "<svg width=\"200px\" height=\"200px\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10px\" y=\"10px\" width=\"80px\" height=\"80px\" fill=\"blue\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"green\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgFilterEffectsBattery001
 * @tc.desc: Test filter effects with feFlood and feColorMatrix
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgFilterEffectsBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<filter id=\"floodFilter\">"
            "<feFlood flood-color=\"red\" flood-opacity=\"0.5\" />"
            "</filter>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"blue\""
            " filter=\"url(#floodFilter)\" />"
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
            "<filter id=\"floodFilter2\">"
            "<feFlood x=\"10\" y=\"10\" width=\"80\" height=\"80\""
            " flood-color=\"green\" flood-opacity=\"0.8\" />"
            "</filter>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"blue\""
            " filter=\"url(#floodFilter2)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgFilterEffectsBattery001P2
 * @tc.desc: Test filter effects with feFlood and feColorMatrix (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgFilterEffectsBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<filter id=\"cmFilter\">"
            "<feColorMatrix type=\"matrix\""
            " values=\"1 0 0 0 0  0 1 0 0 0  0 0 1 0 0  0 0 0 1 0\" />"
            "</filter>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\""
            " filter=\"url(#cmFilter)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgMaskOnDrawBattery001
 * @tc.desc: Test SvgMask::OnDrawTraversedBefore with mask elements
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgMaskOnDrawBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<mask id=\"mask1\">"
            "<rect x=\"0\" y=\"0\" width=\"200\" height=\"200\" fill=\"white\" />"
            "</mask>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\""
            " mask=\"url(#mask1)\" />"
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
            "<mask id=\"mask2\" maskUnits=\"userSpaceOnUse\""
            " x=\"0\" y=\"0\" width=\"200\" height=\"200\">"
            "<rect x=\"0\" y=\"0\" width=\"200\" height=\"200\" fill=\"white\" />"
            "</mask>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"blue\""
            " mask=\"url(#mask2)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgStopParseAttrsBattery001
 * @tc.desc: Test SvgStop::ParseAndSetSpecializedAttr with stop-color and stop-opacity
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgStopParseAttrsBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<linearGradient id=\"lg_none\">"
            "<stop offset=\"0%\" stop-color=\"none\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" />"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#lg_none)\" />"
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
            "<linearGradient id=\"lg_op\">"
            "<stop offset=\"0%\" stop-color=\"red\" stop-opacity=\"0.5\" />"
            "<stop offset=\"100%\" stop-color=\"blue\" stop-opacity=\"1\" />"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#lg_op)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgStopParseAttrsBattery001P2
 * @tc.desc: Test SvgStop::ParseAndSetSpecializedAttr with stop-color and stop-opacity (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgStopParseAttrsBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<linearGradient id=\"lg_style\">"
            "<stop offset=\"0%\" style=\"stop-color:red;stop-opacity:0.8\" />"
            "<stop offset=\"100%\" style=\"stop-color:blue;stop-opacity:1\" />"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#lg_style)\" />"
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
            "<radialGradient id=\"rg_multi\">"
            "<stop offset=\"0%\" stop-color=\"white\" />"
            "<stop offset=\"50%\" stop-color=\"yellow\" />"
            "<stop offset=\"100%\" stop-color=\"red\" />"
            "</radialGradient>"
            "</defs>"
            "<circle cx=\"100\" cy=\"100\" r=\"80\" fill=\"url(#rg_multi)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgPathGetPathBattery001
 * @tc.desc: Test SvgPath::GetPath with OBJECT_BOUNDING_BOX
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgPathGetPathBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<clipPath id=\"clip_path1\" clipPathUnits=\"objectBoundingBox\">"
            "<path d=\"M 0.1 0.1 L 0.9 0.1 L 0.5 0.9 Z\" />"
            "</clipPath>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"180\" height=\"180\" fill=\"red\""
            " clip-path=\"url(#clip_path1)\" />"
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
            "<path d=\"M 10 10 L 190 10 L 100 190 Z\" fill=\"blue\" />"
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
            "<path d=\"M 10 80 C 40 10, 65 10, 95 80 S 150 150, 180 80\""
            " fill=\"none\" stroke=\"black\" stroke-width=\"2\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgClipPathAsPathBattery001
 * @tc.desc: Test SvgClipPath::AsPath with various clipPath configurations
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgClipPathAsPathBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<clipPath id=\"cp1\" clipPathUnits=\"userSpaceOnUse\">"
            "<rect x=\"20\" y=\"20\" width=\"160\" height=\"160\" />"
            "</clipPath>"
            "</defs>"
            "<rect x=\"0\" y=\"0\" width=\"200\" height=\"200\" fill=\"red\""
            " clip-path=\"url(#cp1)\" />"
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
            "<clipPath id=\"cp2\" clipPathUnits=\"objectBoundingBox\">"
            "<rect x=\"0.1\" y=\"0.1\" width=\"0.8\" height=\"0.8\" />"
            "</clipPath>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"180\" height=\"180\" fill=\"blue\""
            " clip-path=\"url(#cp2)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgClipPathAsPathBattery001P2
 * @tc.desc: Test SvgClipPath::AsPath with various clipPath configurations (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgClipPathAsPathBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<clipPath id=\"cp3\">"
            "<circle cx=\"100\" cy=\"100\" r=\"80\" />"
            "</clipPath>"
            "</defs>"
            "<rect x=\"0\" y=\"0\" width=\"200\" height=\"200\" fill=\"green\""
            " clip-path=\"url(#cp3)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgNodeContainerRectBattery001
 * @tc.desc: Test containerRect when rsBounds width/height <= 0
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgNodeContainerRectBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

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

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<line x1=\"50\" y1=\"50\" x2=\"50\" y2=\"50\" stroke=\"black\" stroke-width=\"2\" />"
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
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGraphicGradientHasColorsBattery001
 * @tc.desc: Test gradient without colors
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgGraphicGradientHasColorsBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<linearGradient id=\"empty_grad\">"
            "</linearGradient>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"url(#empty_grad)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

/**
 * @tc.name: SvgGDepthGuardBattery001
 * @tc.desc: Test SvgG::AsPath depth guard with nested groups
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgGDepthGuardBattery001, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<g id=\"outer\">"
            "<g id=\"inner\">"
            "<rect x=\"10\" y=\"10\" width=\"50\" height=\"50\" fill=\"red\" />"
            "<circle cx=\"100\" cy=\"100\" r=\"30\" fill=\"blue\" />"
            "</g>"
            "<rect x=\"120\" y=\"120\" width=\"50\" height=\"50\" fill=\"green\" />"
            "</g>"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            RefPtr<SvgNode> outerGroup;
            for (const auto& child : svgDom->root_->children_) {
                auto g = AceType::DynamicCast<SvgG>(child);
                if (g) {
                    outerGroup = child;
                    break;
                }
            }
            if (outerGroup) {
                auto gOuter = AceType::DynamicCast<SvgG>(outerGroup);
                if (gOuter) {
                    auto path1 = gOuter->AsPath(Size(200.0f, 200.0f));
                    SvgLengthScaleRule rule(Rect(), Size(200.0f, 200.0f), SvgLengthScaleUnit::USER_SPACE_ON_USE);
                    auto path2 = gOuter->AsPath(rule);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGDepthGuardBattery001P2
 * @tc.desc: Test SvgG::AsPath depth guard with nested groups (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgGDepthGuardBattery001P2, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<g id=\"empty_g\"></g>"
            "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            for (const auto& child : svgDom->root_->children_) {
                auto g = AceType::DynamicCast<SvgG>(child);
                if (g) {
                    auto path = g->AsPath(Size(200.0f, 200.0f));
                    break;
                }
            }
        }
    }
}

/**
 * @tc.name: SvgSvgDepthGuardBattery001
 * @tc.desc: Test SvgSvg::AsPath depth guard
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgSvgDepthGuardBattery001, TestSize.Level1)
{
    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<rect x=\"10\" y=\"10\" width=\"50\" height=\"50\" fill=\"red\" />"
            "<circle cx=\"130\" cy=\"130\" r=\"40\" fill=\"blue\" />"
            "<line x1=\"0\" y1=\"0\" x2=\"200\" y2=\"200\" stroke=\"green\" stroke-width=\"2\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto path1 = svgRoot->AsPath(Size(200.0f, 200.0f));
                SvgLengthScaleRule rule(Rect(), Size(200.0f, 200.0f), SvgLengthScaleUnit::USER_SPACE_ON_USE);
                auto path2 = svgRoot->AsPath(rule);
                auto path3 = svgRoot->AsPath(rule);
            }
        }
    }
}

/**
 * @tc.name: SvgPatternTileRectBattery001
 * @tc.desc: Test SvgPattern tileRect with pattern fill
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg4, SvgPatternTileRectBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        const std::string svg =
            "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<defs>"
            "<pattern id=\"pat1\" x=\"0\" y=\"0\" width=\"20\" height=\"20\""
            " patternUnits=\"userSpaceOnUse\">"
            "<rect x=\"0\" y=\"0\" width=\"10\" height=\"10\" fill=\"red\" />"
            "<rect x=\"10\" y=\"10\" width=\"10\" height=\"10\" fill=\"blue\" />"
            "</pattern>"
            "</defs>"
            "<rect x=\"0\" y=\"0\" width=\"200\" height=\"200\" fill=\"url(#pat1)\" />"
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
            "<pattern id=\"pat2\" x=\"0\" y=\"0\" width=\"0.2\" height=\"0.2\""
            " patternUnits=\"objectBoundingBox\">"
            "<circle cx=\"0.1\" cy=\"0.1\" r=\"0.05\" fill=\"green\" />"
            "</pattern>"
            "</defs>"
            "<rect x=\"10\" y=\"10\" width=\"180\" height=\"180\" fill=\"url(#pat2)\" />"
            "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom && svgDom->root_) {
            svgDom->root_->Draw(mockCanvas, Size(200.0f, 200.0f), std::nullopt);
        }
    }
}

} // namespace OHOS::Ace::NG
