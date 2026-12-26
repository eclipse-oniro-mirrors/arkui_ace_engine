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

class ParseCoverageNg12 : public testing::Test {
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
 * @tc.name: SvgNodeOpacityClamp001
 * @tc.desc: Test opacity clamping
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgNodeOpacityClamp001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("opacity", "2.0");
        EXPECT_TRUE(rect->attributes_.hasOpacity);
        EXPECT_NEAR(rect->attributes_.opacity, 1.0, 0.01);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("opacity", "-0.5");
        EXPECT_TRUE(rect->attributes_.hasOpacity);
        EXPECT_NEAR(rect->attributes_.opacity, 0.0, 0.01);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("opacity", "0.7");
        EXPECT_TRUE(rect->attributes_.hasOpacity);
        EXPECT_NEAR(rect->attributes_.opacity, 0.7, 0.01);
    }
}

/**
 * @tc.name: SvgUseAsPathHrefResolve001
 * @tc.desc: Test AsPath with href resolve guards
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgUseAsPathHrefResolve001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u20' href='#nonexistent'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u20");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    Size viewPort(100, 100);
                    auto path = useNode->AsPath(viewPort);
                    EXPECT_FALSE(path.IsValid());
                }
            }
        }
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "";
        Size viewPort(100, 100);
        auto path = use->AsPath(viewPort);
        EXPECT_FALSE(path.IsValid());
    }
}

/**
 * @tc.name: SvgUseOnDrawHrefResolve001
 * @tc.desc: Test OnDraw with href resolve guards
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgUseOnDrawHrefResolve001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        use->OnDraw(mockCanvas, rule);
        EXPECT_EQ(use->attributes_.href, "");
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "someId";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        use->OnDraw(mockCanvas, rule);
        EXPECT_EQ(use->attributes_.href, "someId");
    }
}

/**
 * @tc.name: SvgUseParseSpecializedAttr001
 * @tc.desc: Test ParseAndSetSpecializedAttr with various attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgUseParseSpecializedAttr001, TestSize.Level1)
{
    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        auto result = useNode->ParseAndSetSpecializedAttr("viewBox", "");
        EXPECT_TRUE(result);
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->ParseAndSetSpecializedAttr("viewBox", "0 0 100 200");
        EXPECT_NEAR(useNode->useAttr_.viewBox.Width(), 100.0, 0.01);
        EXPECT_NEAR(useNode->useAttr_.viewBox.Height(), 200.0, 0.01);
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->ParseAndSetSpecializedAttr("viewBox", "0 0 100");
        EXPECT_NEAR(useNode->useAttr_.viewBox.Width(), 0.0, 0.01);
        EXPECT_NEAR(useNode->useAttr_.viewBox.Height(), 0.0, 0.01);
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->ParseAndSetSpecializedAttr("width", "75");
        EXPECT_NEAR(useNode->useAttr_.width.Value(), 75.0, 0.01);
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->ParseAndSetSpecializedAttr("x", "15");
        EXPECT_NEAR(useNode->useAttr_.x.Value(), 15.0, 0.01);
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->ParseAndSetSpecializedAttr("y", "25");
        EXPECT_NEAR(useNode->useAttr_.y.Value(), 25.0, 0.01);
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        auto result = useNode->ParseAndSetSpecializedAttr("unknown_attr", "value");
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgSvgParseViewBox001
 * @tc.desc: Test ParseViewBox with various inputs
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgSvgParseViewBox001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100' viewBox=''>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100' viewBox='0 0 100'>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100' viewBox='10 20 200 300'>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto viewBox = svgRoot->GetViewBox();
                EXPECT_NEAR(viewBox.Width(), 200.0, 0.01);
                EXPECT_NEAR(viewBox.Height(), 300.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100' viewBox='0 0 100 100 200'>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgSvgParsePreserveAspectRatio001
 * @tc.desc: Test ParsePreserveAspectRatio with various values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgSvgParsePreserveAspectRatio001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio=''>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='none'>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto par = svgRoot->GetPreserveAspectRatio();
                EXPECT_EQ(static_cast<int>(par.svgAlign), static_cast<int>(SvgAlign::ALIGN_NONE));
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMidYMid slice'>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto par = svgRoot->GetPreserveAspectRatio();
                EXPECT_EQ(static_cast<int>(par.meetOrSlice), static_cast<int>(SvgMeetOrSlice::SLICE));
            }
        }
    }
}

/**
 * @tc.name: SvgSvgParsePreserveAspectRatio001P2
 * @tc.desc: Test ParsePreserveAspectRatio with xMinYMin meet and extra tokens
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgSvgParsePreserveAspectRatio001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMinYMin meet'>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto par = svgRoot->GetPreserveAspectRatio();
                EXPECT_EQ(static_cast<int>(par.svgAlign), static_cast<int>(SvgAlign::ALIGN_XMIN_YMIN));
                EXPECT_EQ(static_cast<int>(par.meetOrSlice), static_cast<int>(SvgMeetOrSlice::MEET));
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMidYMid meet extra'>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgSvgAsPath001
 * @tc.desc: Test SvgSvg::AsPath with children
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgSvgAsPath001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r70' width='50' height='50' fill='red'/>"
                          "<circle id='c10' cx='25' cy='25' r='10' fill='blue'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                Size viewPort(100, 100);
                auto path = svgRoot->AsPath(viewPort);
                EXPECT_FALSE(path.IsValid());
            }
        }
    }
}

/**
 * @tc.name: SvgSvgAdjustContentArea001
 * @tc.desc: Test AdjustContentAreaByViewBox with invalid viewBox
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgSvgAdjustContentArea001, TestSize.Level1)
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
}

/**
 * @tc.name: SvgAttrParserCheckColorAlpha001
 * @tc.desc: Test CheckColorAlpha with rgba format
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAttrParserCheckColorAlpha001, TestSize.Level1)
{
    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(255,0,0,0.5)", result);
        EXPECT_TRUE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(0,128,0,1.0)", result);
        EXPECT_TRUE(ok);
    }

    {
        Color result;
        std::string longR = "rgba(999999,0,0,0.5)";
        bool ok = SvgAttributesParser::CheckColorAlpha(longR, result);
        EXPECT_FALSE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("not_a_color", result);
        EXPECT_FALSE(ok);
    }
}

/**
 * @tc.name: SvgAttrParserGetTransformOrigin001
 * @tc.desc: Test GetTransformOrigin with various params
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAttrParserGetTransformOrigin001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformOrigin("");
        EXPECT_NEAR(result.first.Value(), 0.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 0.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("50px");
        EXPECT_NEAR(result.first.Value(), 50.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("30px 40px");
        EXPECT_NEAR(result.first.Value(), 30.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 40.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("10px 20px 30px");
        EXPECT_NEAR(result.first.Value(), 10.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 20.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserGetTransformInfo001
 * @tc.desc: Test GetTransformInfo with various transforms
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAttrParserGetTransformInfo001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("invalidFunc(10)");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20)");
        EXPECT_EQ(result.size(), 1u);
        if (!result.empty()) {
            EXPECT_EQ(result[0].funcType, "translate");
            EXPECT_EQ(result[0].paramVec.size(), 2u);
        }
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("rotate(45)");
        EXPECT_EQ(result.size(), 1u);
        if (!result.empty()) {
            EXPECT_EQ(result[0].funcType, "rotate");
        }
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("scale(2,3)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("matrix(1,0,0,1,0,0)");
        EXPECT_EQ(result.size(), 1u);
    }
}

/**
 * @tc.name: SvgAttrParserGetTransformInfo001P2
 * @tc.desc: Test GetTransformInfo with matrix, combined and invalid transforms
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAttrParserGetTransformInfo001P2, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20) rotate(45)");
        EXPECT_EQ(result.size(), 2u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10 20)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(50%,20)");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate()");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("   ");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("skewX(30)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("skewY(15)");
        EXPECT_EQ(result.size(), 1u);
    }
}

/**
 * @tc.name: SvgAttrParserComputeScale001
 * @tc.desc: Test ComputeScale with ALIGN_NONE and SLICE
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAttrParserComputeScale001, TestSize.Level1)
{
    {
        Size viewBox(100, 50);
        Size viewPort(200, 200);
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_NONE;
        par.meetOrSlice = SvgMeetOrSlice::MEET;
        float scaleX = 0, scaleY = 0;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 2.0f, 0.01);
        EXPECT_NEAR(scaleY, 4.0f, 0.01);
    }

    {
        Size viewBox(100, 50);
        Size viewPort(200, 200);
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_XMID_YMID;
        par.meetOrSlice = SvgMeetOrSlice::SLICE;
        float scaleX = 0, scaleY = 0;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 4.0f, 0.01);
        EXPECT_NEAR(scaleY, 4.0f, 0.01);
    }

    {
        Size viewBox(100, 50);
        Size viewPort(200, 200);
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_XMID_YMID;
        par.meetOrSlice = SvgMeetOrSlice::MEET;
        float scaleX = 0, scaleY = 0;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 2.0f, 0.01);
        EXPECT_NEAR(scaleY, 2.0f, 0.01);
    }

    {
        Size viewBox(0, 0);
        Size viewPort(200, 200);
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_XMID_YMID;
        par.meetOrSlice = SvgMeetOrSlice::MEET;
        float scaleX = 1.0f, scaleY = 1.0f;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 1.0f, 0.01);
        EXPECT_NEAR(scaleY, 1.0f, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserComputeTranslate001
 * @tc.desc: Test ComputeTranslate with various alignments
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAttrParserComputeTranslate001, TestSize.Level1)
{
    Size viewBox(100, 50);
    Size viewPort(200, 200);
    float scaleX = 2.0f;
    float scaleY = 2.0f;

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMIN_YMIN, tx, ty);
        EXPECT_NEAR(tx, 0.0f, 0.01);
        EXPECT_NEAR(ty, 0.0f, 0.01);
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMIN_YMID, tx, ty);
        EXPECT_NEAR(tx, 0.0f, 0.01);
        EXPECT_NEAR(ty, (200 - 50 * 2.0f) * 0.5f, 0.01);
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMIN_YMAX, tx, ty);
        EXPECT_NEAR(tx, 0.0f, 0.01);
        EXPECT_NEAR(ty, 200 - 50 * 2.0f, 0.01);
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMID_YMIN, tx, ty);
        EXPECT_NEAR(tx, (200 - 100 * 2.0f) * 0.5f, 0.01);
        EXPECT_NEAR(ty, 0.0f, 0.01);
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMID_YMAX, tx, ty);
        EXPECT_NEAR(tx, (200 - 100 * 2.0f) * 0.5f, 0.01);
        EXPECT_NEAR(ty, 200 - 50 * 2.0f, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserComputeTranslate001P2
 * @tc.desc: Test ComputeTranslate with xmax and xmid ymid alignments
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAttrParserComputeTranslate001P2, TestSize.Level1)
{
    Size viewBox(100, 50);
    Size viewPort(200, 200);
    float scaleX = 2.0f;
    float scaleY = 2.0f;
    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMAX_YMIN, tx, ty);
        EXPECT_NEAR(tx, 200 - 100 * 2.0f, 0.01);
        EXPECT_NEAR(ty, 0.0f, 0.01);
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMAX_YMID, tx, ty);
        EXPECT_NEAR(tx, 200 - 100 * 2.0f, 0.01);
        EXPECT_NEAR(ty, (200 - 50 * 2.0f) * 0.5f, 0.01);
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMAX_YMAX, tx, ty);
        EXPECT_NEAR(tx, 200 - 100 * 2.0f, 0.01);
        EXPECT_NEAR(ty, 200 - 50 * 2.0f, 0.01);
    }

    {
        float tx = 0, ty = 0;
        SvgAttributesParser::ComputeTranslate(viewBox, viewPort, scaleX, scaleY, SvgAlign::ALIGN_XMID_YMID, tx, ty);
        EXPECT_NEAR(tx, (200 - 100 * 2.0f) * 0.5f, 0.01);
        EXPECT_NEAR(ty, (200 - 50 * 2.0f) * 0.5f, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserParseSvgAlign001
 * @tc.desc: Test ParseSvgAlign with various values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAttrParserParseSvgAlign001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::ParseSvgAlign("xMidYMid");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(SvgAlign::ALIGN_XMID_YMID));
    }

    {
        auto result = SvgAttributesParser::ParseSvgAlign("none");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(SvgAlign::ALIGN_NONE));
    }

    {
        auto result = SvgAttributesParser::ParseSvgAlign("unknownAlign");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(SvgAlign::ALIGN_XMID_YMID));
    }

    {
        auto result = SvgAttributesParser::ParseSvgAlign("xMinYMin");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(SvgAlign::ALIGN_XMIN_YMIN));
    }

    {
        auto result = SvgAttributesParser::ParseSvgAlign("xMaxYMax");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(SvgAlign::ALIGN_XMAX_YMAX));
    }
}

/**
 * @tc.name: SvgAttrParserParseMeetOrSlice001
 * @tc.desc: Test ParseSvgMeetOrSlice
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAttrParserParseMeetOrSlice001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::ParseSvgMeetOrSlice("meet");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(SvgMeetOrSlice::MEET));
    }

    {
        auto result = SvgAttributesParser::ParseSvgMeetOrSlice("slice");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(SvgMeetOrSlice::SLICE));
    }

    {
        auto result = SvgAttributesParser::ParseSvgMeetOrSlice("unknown");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(SvgMeetOrSlice::MEET));
    }
}

/**
 * @tc.name: SvgAttrParserStringToDimension001
 * @tc.desc: Test StringToDimensionWithUnitSvg with various units
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAttrParserStringToDimension001, TestSize.Level1)
{
    {
        Dimension dim(99.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("auto", dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("50%", dim);
        EXPECT_NEAR(dim.Value(), 0.5, 0.01);
        EXPECT_EQ(static_cast<int>(dim.Unit()), static_cast<int>(DimensionUnit::PERCENT));
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("100px", dim);
        EXPECT_NEAR(dim.Value(), 100.0, 0.01);
        EXPECT_EQ(static_cast<int>(dim.Unit()), static_cast<int>(DimensionUnit::PX));
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("50vp", dim);
        EXPECT_NEAR(dim.Value(), 50.0, 0.01);
        EXPECT_EQ(static_cast<int>(dim.Unit()), static_cast<int>(DimensionUnit::VP));
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("20fp", dim);
        EXPECT_NEAR(dim.Value(), 20.0, 0.01);
        EXPECT_EQ(static_cast<int>(dim.Unit()), static_cast<int>(DimensionUnit::FP));
    }
}

/**
 * @tc.name: SvgAttrParserStringToDimension001P2
 * @tc.desc: Test StringToDimensionWithUnitSvg with lpx, plain number and invalid units
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAttrParserStringToDimension001P2, TestSize.Level1)
{
    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("30lpx", dim);
        EXPECT_NEAR(dim.Value(), 30.0, 0.01);
        EXPECT_EQ(static_cast<int>(dim.Unit()), static_cast<int>(DimensionUnit::LPX));
    }

    {
        Dimension dim;
        SvgAttributesParser::StringToDimensionWithUnitSvg("42", dim);
        EXPECT_NEAR(dim.Value(), 42.0, 0.01);
        EXPECT_EQ(static_cast<int>(dim.Unit()), static_cast<int>(DimensionUnit::PX));
    }

    {
        Dimension dim(99.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("10em", dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }

    {
        Dimension dim(99.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("abc", dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserParseDimensionFeature001
 * @tc.desc: Test ParseDimension with featureEnable flag
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAttrParserParseDimensionFeature001, TestSize.Level1)
{
    {
        Dimension dim;
        SvgAttributesParser::ParseDimension("50", dim, false, false);
        EXPECT_NEAR(dim.Value(), 50.0, 0.01);
    }

    {
        Dimension dim;
        SvgAttributesParser::ParseDimension("50px", dim, true, false);
        EXPECT_NEAR(dim.Value(), 50.0, 0.01);
        EXPECT_EQ(static_cast<int>(dim.Unit()), static_cast<int>(DimensionUnit::PX));
    }
}

/**
 * @tc.name: SvgAnimationCreatePropertyAnimation001
 * @tc.desc: Test CreatePropertyAnimation with existing animator
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgAnimationCreatePropertyAnimation001, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        EXPECT_EQ(anim->animator_, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r80' width='50' height='50' fill='red'>"
                          "<animate id='a20' attributeName='fill-opacity' from='1' to='0' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        auto anim = FindNodeById(svgDom->root_, "a20");
        EXPECT_NE(anim, nullptr);
    }
}

/**
 * @tc.name: SvgImageOnDrawSrcType001
 * @tc.desc: Test OnDraw with various src types
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgImageOnDrawSrcType001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "https://example.com/image.png";
        image->imageAttr_.width = Dimension(50);
        image->imageAttr_.height = Dimension(50);
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
        EXPECT_EQ(image->imageAttr_.href, "https://example.com/image.png");
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "https://example.com/image.png";
        image->imageAttr_.width = Dimension(50);
        image->imageAttr_.height = Dimension(50);
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        image->OnDraw(mockCanvas, rule);
        EXPECT_EQ(image->imageAttr_.href, "https://example.com/image.png");
    }
}

/**
 * @tc.name: SvgImageDomParseMore001
 * @tc.desc: Test SvgImage DOM parsing with various attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgImageDomParseMore001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img10' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto img = FindNodeById(svgDom->root_, "img10");
            if (img) {
                auto imageNode = AceType::DynamicCast<SvgImage>(img);
                if (imageNode) {
                    EXPECT_EQ(imageNode->imageAttr_.href, "");
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img11' href='test.png' width='0' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto img = FindNodeById(svgDom->root_, "img11");
            if (img) {
                auto imageNode = AceType::DynamicCast<SvgImage>(img);
                if (imageNode) {
                    EXPECT_NEAR(imageNode->imageAttr_.width.Value(), 0.0, 0.01);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicSetBrushColor001
 * @tc.desc: Test SetBrushColor with various conditions
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgGraphicSetBrushColor001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r90' width='50' height='50' fill='none'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r90");
            if (rect) {
                EXPECT_FALSE(rect->attributes_.fillState.IsFillNone());
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r91' width='50' height='50' fill='green'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r91");
            if (rect) {
                EXPECT_TRUE(rect->attributes_.fillState.HasColor());
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicGetFillType001
 * @tc.desc: Test GetFillType with various fill states
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgGraphicGetFillType001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->attributes_.fillState.SetIsFillNone(true);
        auto type = graphic->GetFillType();
        EXPECT_EQ(static_cast<int>(type), static_cast<int>(PaintType::NONE));
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->attributes_.fillState.SetColor(Color::RED);
        auto type = graphic->GetFillType();
        EXPECT_EQ(static_cast<int>(type), static_cast<int>(PaintType::COLOR));
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->attributes_.fillState.SetHref("someGradient");
        auto type = graphic->GetFillType();
        EXPECT_EQ(static_cast<int>(type), static_cast<int>(PaintType::NONE));
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        auto type = graphic->GetFillType();
        EXPECT_EQ(static_cast<int>(type), static_cast<int>(PaintType::COLOR));
    }
}

/**
 * @tc.name: SvgGraphicInitBrushPen001
 * @tc.desc: Test InitBrush and InitPenFill with various PaintTypes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgGraphicInitBrushPen001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->attributes_.strokeState.SetColor(Color::RED);
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        RSPen pen;
        auto result = graphic->InitPenFill(pen, ctx, PaintType::COLOR);
        EXPECT_TRUE(result);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        RSPen pen;
        auto result = graphic->InitPenFill(pen, ctx, PaintType::PATTERN);
        EXPECT_TRUE(result);
    }
}

/**
 * @tc.name: SvgNodeStrokeDasharrayFormats001
 * @tc.desc: Test stroke-dasharray with various formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgNodeStrokeDasharrayFormats001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-dasharray", "");
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r95' stroke-dasharray='10,5,3' stroke-width='1' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r95");
            if (rect) {
                auto lineDash = rect->attributes_.strokeState.GetLineDash().lineDash;
                EXPECT_EQ(lineDash.size(), 3u);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r96' stroke-dasharray='10 5 3' stroke-width='1' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r96");
            if (rect) {
                auto lineDash = rect->attributes_.strokeState.GetLineDash().lineDash;
                EXPECT_EQ(lineDash.size(), 3u);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r97' stroke-dasharray='10' stroke-width='1' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r97");
            if (rect) {
                auto lineDash = rect->attributes_.strokeState.GetLineDash().lineDash;
                EXPECT_EQ(lineDash.size(), 1u);
            }
        }
    }
}

/**
 * @tc.name: SvgNodePatternTransform001
 * @tc.desc: Test patternTransform attribute
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgNodePatternTransform001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("patternTransform", "rotate(45)");
        EXPECT_EQ(rect->attributes_.transform, "");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("patternTransform", "translate(10,20)");
        EXPECT_EQ(rect->attributes_.transform, "");
    }
}

/**
 * @tc.name: SvgNodeStrokeLineCapJoinAll001
 * @tc.desc: Test all stroke-linecap and stroke-linejoin values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgNodeStrokeLineCapJoinAll001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-linecap", "round");
        EXPECT_EQ(static_cast<int>(rect->attributes_.strokeState.GetLineCap()),
            static_cast<int>(LineCapStyle::ROUND));
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-linecap", "butt");
        EXPECT_EQ(static_cast<int>(rect->attributes_.strokeState.GetLineCap()),
            static_cast<int>(LineCapStyle::BUTT));
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-linejoin", "bevel");
        EXPECT_EQ(static_cast<int>(rect->attributes_.strokeState.GetLineJoin()),
            static_cast<int>(LineJoinStyle::BEVEL));
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-linejoin", "miter");
        EXPECT_EQ(static_cast<int>(rect->attributes_.strokeState.GetLineJoin()),
            static_cast<int>(LineJoinStyle::MITER));
    }
}

/**
 * @tc.name: SvgSvgAutoMirror001
 * @tc.desc: Test automirror attribute
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgSvgAutoMirror001, TestSize.Level1)
{
    {
        auto svgNode = AceType::MakeRefPtr<SvgSvg>();
        svgNode->ParseAndSetSpecializedAttr("automirror", "true");
        EXPECT_TRUE(svgNode->svgAttr_.autoMirror);
    }

    {
        auto svgNode = AceType::MakeRefPtr<SvgSvg>();
        svgNode->ParseAndSetSpecializedAttr("automirror", "false");
        EXPECT_FALSE(svgNode->svgAttr_.autoMirror);
    }
}

/**
 * @tc.name: SvgSvgHeightWidth001
 * @tc.desc: Test SvgSvg height/width parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgSvgHeightWidth001, TestSize.Level1)
{
    {
        auto svgNode = AceType::MakeRefPtr<SvgSvg>();
        svgNode->ParseAndSetSpecializedAttr("height", "200");
        EXPECT_NEAR(svgNode->svgAttr_.height.Value(), 200.0, 0.01);
    }

    {
        auto svgNode = AceType::MakeRefPtr<SvgSvg>();
        svgNode->ParseAndSetSpecializedAttr("width", "300");
        EXPECT_NEAR(svgNode->svgAttr_.width.Value(), 300.0, 0.01);
    }
}

/**
 * @tc.name: SvgImageLoadBase64More001
 * @tc.desc: Test LoadBase64Image with various inputs
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgImageLoadBase64More001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadBase64Image("data:image/png;base64,iVBORw0KGgoAAAANSUhEUg==");
        EXPECT_NE(result, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadBase64Image("data:image/png;base64,AA==");
        EXPECT_NE(result, nullptr);
    }
}

/**
 * @tc.name: SvgNodeSetAttrUnknown001
 * @tc.desc: Test SetAttr with unknown attribute name
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg12, SvgNodeSetAttrUnknown001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("opacity", "0.5");
        EXPECT_TRUE(rect->attributes_.hasOpacity);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("totally_unknown_xyz", "value");
        EXPECT_FALSE(rect->attributes_.hasOpacity);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("id", "testId");
        EXPECT_EQ(rect->nodeId_, "");
    }
}

} // namespace OHOS::Ace::NG
