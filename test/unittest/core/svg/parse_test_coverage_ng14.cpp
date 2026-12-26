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

class ParseCoverageNg14 : public testing::Test {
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
 * @tc.name: SvgUseDomParsingNg14_001
 * @tc.desc: Test SvgUse DOM parsing with more attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg14, SvgUseDomParsingNg14_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='r200' width='50' height='50' fill='red'/></defs>"
                          "<use id='u10' href='#r200' automirror='true'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u10");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    EXPECT_TRUE(useNode->useAttr_.autoMirror);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='r201' width='50' height='50' fill='red'/></defs>"
                          "<use id='u11' href='#r201' automirror='false'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u11");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    EXPECT_FALSE(useNode->useAttr_.autoMirror);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='r202' width='50' height='50' fill='red'/></defs>"
                          "<use id='u12' href='#r202' viewBox='0 0 100 100'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u12");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    EXPECT_NEAR(useNode->useAttr_.viewBox.Width(), 100.0, 0.01);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgSvgAdjustContentAreaViewBox001
 * @tc.desc: Test AdjustContentAreaByViewBox with invalid viewBox
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg14, SvgSvgAdjustContentAreaViewBox001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100' viewBox='0 0 0 100'>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100' viewBox='0 0 100 0'>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100' viewBox='0 0 50 50'>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg viewBox='0 0 50 50'>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgAttrParserParseDimension001
 * @tc.desc: Test ParseDimension with feature enable/disable
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg14, SvgAttrParserParseDimension001, TestSize.Level1)
{
    {
        Dimension dim(0.0);
        SvgAttributesParser::ParseDimension("50px", dim, false, false);
        EXPECT_NEAR(dim.Value(), 50.0, 0.01);
    }

    {
        Dimension dim(0.0);
        SvgAttributesParser::ParseDimension("50px", dim, true, false);
        EXPECT_NEAR(dim.Value(), 50.0, 0.01);
    }

    {
        Dimension dim(0.0);
        SvgAttributesParser::ParseDimension("30vp", dim, true, false);
        EXPECT_NEAR(dim.Value(), 30.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserParseDouble001
 * @tc.desc: Test ParseDouble
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg14, SvgAttrParserParseDouble001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::ParseDouble("3.14");
        EXPECT_NEAR(result, 3.14, 0.01);
    }

    {
        auto result = SvgAttributesParser::ParseDouble("42");
        EXPECT_NEAR(result, 42.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::ParseDouble("-10.5");
        EXPECT_NEAR(result, -10.5, 0.01);
    }

    {
        auto result = SvgAttributesParser::ParseDouble("abc");
        EXPECT_NEAR(result, 0.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserIsValidFuncType001
 * @tc.desc: Test IsValidFuncType with all valid types
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg14, SvgAttrParserIsValidFuncType001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("matrix(1,0,0,1,0,0)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("rotate(45)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("scale(2)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("skewX(30)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("skewY(15)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("invalid(10)");
        EXPECT_TRUE(result.empty());
    }
}

} // namespace OHOS::Ace::NG
