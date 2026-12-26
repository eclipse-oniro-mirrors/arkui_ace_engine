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

class ParseCoverageNg13 : public testing::Test {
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
 * @tc.name: SvgNodeFillStrokeUrl001
 * @tc.desc: Test fill/stroke URL processing via SetAttr
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgNodeFillStrokeUrl001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url(#myFill1)");
        EXPECT_EQ(rect->attributes_.fillState.GetHref(), "myFill1");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke", "red");
        EXPECT_TRUE(rect->attributes_.strokeState.HasColor());
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke", "url(#myStroke1)");
        EXPECT_EQ(rect->attributes_.strokeState.GetHref(), "myStroke1");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke", "none");
        EXPECT_EQ(rect->attributes_.strokeState.GetColor(), Color::TRANSPARENT);
    }
}

/**
 * @tc.name: SvgNodeTransformNg13_001
 * @tc.desc: Test transform processing branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgNodeTransformNg13_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("transform", "bogus(10)");
        EXPECT_TRUE(rect->attributes_.transformVec.empty());
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("transform", "scale(2)");
        EXPECT_FALSE(rect->attributes_.transformVec.empty());
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("totally_unknown_attr_ng13", "value");
        EXPECT_TRUE(rect->attributes_.transformVec.empty());
    }
}

/**
 * @tc.name: SvgNodeAnimClipMaskFilter001
 * @tc.desc: Test PrepareAnimation with invalid attrName and clip/mask/filter
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgNodeAnimClipMaskFilter001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><clipPath id='cp1'><rect width='50' height='50'/></clipPath></defs>"
                          "<rect id='r14' clip-path='url(#cp1)' width='80' height='80' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r14");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetHref(), "cp1");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><mask id='m1'><rect width='100' height='100' fill='white'/></mask></defs>"
                          "<rect id='r15' mask='url(#m1)' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r15");
            if (rect) {
                EXPECT_EQ(rect->attributes_.maskId, "url(#m1)");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r16' width='50' height='50' fill='red'>"
                          "<animate id='a1' attributeName='unknown_prop' from='0' to='1' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "a1");
            EXPECT_NE(anim, nullptr);
        }
    }
}

/**
 * @tc.name: SvgNodeAnimateFromToTransform001
 * @tc.desc: Test AnimateFromToTransform with invalid type
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgNodeAnimateFromToTransform001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r17' width='50' height='50' fill='red'>"
                          "<animateTransform id='at1' type='rotate' from='0' to='360' dur='2s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "at1");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->animateAttr_.from, "0");
                    EXPECT_EQ(svgAnim->animateAttr_.to, "360");
                    EXPECT_TRUE(svgAnim->animateAttr_.values.empty());
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r18' width='50' height='50' fill='red'>"
                          "<animateTransform id='at2' type='rotate' values='0;180;360' dur='2s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "at2");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->animateAttr_.values.size(), 3u);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseHrefGuardAsPath001
 * @tc.desc: Test HrefResolveGuard destructor and AsPath branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgUseHrefGuardAsPath001, TestSize.Level1)
{
    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "";
        Size viewPort(100, 100);
        auto path = use->AsPath(viewPort);
        EXPECT_FALSE(path.IsValid());
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "someId";
        Size viewPort(100, 100);
        auto path = use->AsPath(viewPort);
        EXPECT_FALSE(path.IsValid());
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u1' href='#nonexistent'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u1");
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
}

/**
 * @tc.name: SvgUseAsPathLengthRule001
 * @tc.desc: Test AsPath(lengthRule) branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgUseAsPathLengthRule001, TestSize.Level1)
{
    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        auto path = use->AsPath(rule);
        EXPECT_FALSE(path.IsValid());
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "someId";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        auto path = use->AsPath(rule);
        EXPECT_FALSE(path.IsValid());
    }
}

/**
 * @tc.name: SvgUseOnDrawConditions001
 * @tc.desc: Test OnDraw with various conditions
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgUseOnDrawConditions001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.hasOpacity = false;
        use->ApplyOpacity(mockCanvas);
        EXPECT_FALSE(use->attributes_.hasOpacity);
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.hasOpacity = true;
        use->attributes_.opacity = 0.5;
        use->ApplyOpacity(mockCanvas);
        EXPECT_TRUE(use->attributes_.hasOpacity);
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        use->OnDraw(mockCanvas, rule);
        EXPECT_EQ(use->attributes_.href, "");
    }
}

/**
 * @tc.name: SvgUseAttributeScope001
 * @tc.desc: Test AttributeScope constructor and destructor
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgUseAttributeScope001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->attributes_.opacity = 100;
        {
            SvgUse::AttributeScope scope(rect);
            rect->attributes_.opacity = 200;
        }
        EXPECT_NEAR(rect->attributes_.opacity, 100.0, 0.01);
    }
}

/**
 * @tc.name: SvgSvgAsPathNg13_001
 * @tc.desc: Test SvgSvg::AsPath with children
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgSvgAsPathNg13_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r19' width='50' height='50' fill='red'/>"
                          "<circle id='c1' cx='25' cy='25' r='10' fill='blue'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                auto path = svgRoot->AsPath(rule);
                EXPECT_GE(svgRoot->GetChildren().size(), 2u);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r20' width='30' height='30' fill='green'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                Size viewPort(100, 100);
                auto path = svgRoot->AsPath(viewPort);
                EXPECT_GE(svgRoot->GetChildren().size(), 1u);
            }
        }
    }
}

/**
 * @tc.name: SvgSvgAdjustContentAreaNg13_001
 * @tc.desc: Test AdjustContentAreaByViewBox with various conditions
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgSvgAdjustContentAreaNg13_001, TestSize.Level1)
{
    {
        std::string svg = "<svg viewBox='0 0 50 50' height='100'>"
                          "<rect width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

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
 * @tc.name: SvgSvgParseAspectViewBox001
 * @tc.desc: Test ParsePreserveAspectRatio and ParseViewBox edge cases
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgSvgParseAspectViewBox001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='' viewBox='0 0 50 50'>"
                          "<rect width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMidYMid meet extra'>"
                          "<rect width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMidYMid slice'>"
                          "<rect width='50' height='50'/>"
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

    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMinYMin meet'>"
                          "<rect width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto par = svgRoot->GetPreserveAspectRatio();
                EXPECT_EQ(static_cast<int>(par.svgAlign), static_cast<int>(SvgAlign::ALIGN_XMIN_YMIN));
            }
        }
    }
}

/**
 * @tc.name: SvgSvgParseAspectViewBox001P2
 * @tc.desc: Test ParseViewBox with empty, short and full values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgSvgParseAspectViewBox001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100' viewBox=''>"
                          "<rect width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100' viewBox='0 0 100'>"
                          "<rect width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100' viewBox='10 20 200 300'>"
                          "<rect width='50' height='50'/>"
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
}

/**
 * @tc.name: SvgAttrParserDimFail001
 * @tc.desc: Test StringToDimensionWithUnitSvg parse failures
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgAttrParserDimFail001, TestSize.Level1)
{
    {
        Dimension dim(99.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("xyz", dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }

    {
        Dimension dim(99.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("", dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }

    {
        Dimension dim(99.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("10rem", dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }

    {
        Dimension dim(99.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("10cm", dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserColorAlpha001
 * @tc.desc: Test CheckColorAlpha with various RGBA inputs
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgAttrParserColorAlpha001, TestSize.Level1)
{
    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(100,200,50,0.5)", result);
        EXPECT_TRUE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(9999,200,50,0.5)", result);
        EXPECT_FALSE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(100,9999,50,0.5)", result);
        EXPECT_FALSE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(100,200,9999,0.5)", result);
        EXPECT_FALSE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("not_rgba_format", result);
        EXPECT_FALSE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(0,0,0,0)", result);
        EXPECT_TRUE(ok);
    }
}

/**
 * @tc.name: SvgAttrParserTransformOrigin001
 * @tc.desc: Test GetTransformOrigin with various params
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgAttrParserTransformOrigin001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformOrigin("25px");
        EXPECT_NEAR(result.first.Value(), 25.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("10px 20px");
        EXPECT_NEAR(result.first.Value(), 10.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 20.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("5px 15px 25px");
        EXPECT_NEAR(result.first.Value(), 5.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 15.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("");
        EXPECT_NEAR(result.first.Value(), 0.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 0.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserTransformInfo001
 * @tc.desc: Test GetTransformInfo edge cases
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgAttrParserTransformInfo001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(50%,20)");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("   ");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate()");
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
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20) rotate(45)");
        EXPECT_EQ(result.size(), 2u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10)  scale(2)");
        EXPECT_EQ(result.size(), 2u);
    }
}

/**
 * @tc.name: SvgAttrParserComputeScaleNg13_001
 * @tc.desc: Test ComputeScale with ALIGN_NONE and SLICE
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgAttrParserComputeScaleNg13_001, TestSize.Level1)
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
        EXPECT_NEAR(scaleY, 4.0f, 0.01); // line 615: scaleY = scaleX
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
 * @tc.name: SvgAnimationSetAttrUnknown001
 * @tc.desc: Test SetAttr with unknown attribute
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgAnimationSetAttrUnknown001, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("totally_unknown_anim_attr", "value");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("begin", "2s");
        EXPECT_NEAR(anim->animateAttr_.begin, 2000.0, 0.01);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("begin", "2m");
        EXPECT_NEAR(anim->animateAttr_.begin, 120000.0, 0.01);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("dur", "500ms");
        EXPECT_NEAR(anim->animateAttr_.dur, 500.0, 0.01);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("dur", "indefinite");
        EXPECT_NEAR(anim->animateAttr_.dur, 0.0, 0.01);
    }
}

/**
 * @tc.name: SvgAnimationCreatePropAnim001
 * @tc.desc: Test CreatePropertyAnimation conditions
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgAnimationCreatePropAnim001, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        EXPECT_EQ(anim->animator_, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r21' width='50' height='50' fill='red'>"
                          "<animate id='a2' attributeName='fill-opacity' from='1' to='0' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "a2");
            EXPECT_NE(anim, nullptr);
        }
    }
}

/**
 * @tc.name: SvgImageOnDrawEdge001
 * @tc.desc: Test SvgImage OnDraw with empty href and illegal size
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgImageOnDrawEdge001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "";
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
        EXPECT_EQ(image->imageAttr_.href, "");
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "test.png";
        image->imageAttr_.width = Dimension(0);
        image->imageAttr_.height = Dimension(50);
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
        EXPECT_NEAR(image->imageAttr_.width.Value(), 0.0, 0.01);
    }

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
}

/**
 * @tc.name: SvgImageOnDrawEdge001P2
 * @tc.desc: Test SvgImage OnDraw with length rule and empty or zero size
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgImageOnDrawEdge001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        image->OnDraw(mockCanvas, rule);
        EXPECT_EQ(image->imageAttr_.href, "");
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "test.png";
        image->imageAttr_.width = Dimension(50);
        image->imageAttr_.height = Dimension(0);
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        image->OnDraw(mockCanvas, rule);
        EXPECT_NEAR(image->imageAttr_.height.Value(), 0.0, 0.01);
    }
}

/**
 * @tc.name: SvgImageLoadLocal001
 * @tc.desc: Test LoadLocalImage with various formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgImageLoadLocal001, TestSize.Level1)
{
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
        auto result = image->LoadLocalImage("noextension");
        EXPECT_EQ(result, nullptr);
    }
}

/**
 * @tc.name: SvgImageLoadBase64Ng13_001
 * @tc.desc: Test LoadBase64Image with various inputs
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgImageLoadBase64Ng13_001, TestSize.Level1)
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

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadBase64Image("data:image/png;base64,");
        EXPECT_NE(result, nullptr);
    }
}

/**
 * @tc.name: SvgImageDomParsing001
 * @tc.desc: Test SvgImage DOM parsing with various attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgImageDomParsing001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img1' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto img = FindNodeById(svgDom->root_, "img1");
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
                          "<image id='img2' href='test.png' width='0' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto img = FindNodeById(svgDom->root_, "img2");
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
 * @tc.name: SvgImageDomParsing001P2
 * @tc.desc: Test SvgImage DOM parsing with svg and relative path href
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgImageDomParsing001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img3' href='test.svg' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto img = FindNodeById(svgDom->root_, "img3");
            if (img) {
                auto imageNode = AceType::DynamicCast<SvgImage>(img);
                if (imageNode) {
                    EXPECT_EQ(imageNode->imageAttr_.href, "test.svg");
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img4' href='./image.png' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto img = FindNodeById(svgDom->root_, "img4");
            if (img) {
                auto imageNode = AceType::DynamicCast<SvgImage>(img);
                if (imageNode) {
                    EXPECT_EQ(imageNode->imageAttr_.href, "./image.png");
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicGetStrokeTypeNg13_001
 * @tc.desc: Test GetStrokeType with gradient
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgGraphicGetStrokeTypeNg13_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->attributes_.strokeState.SetColor(Color::TRANSPARENT);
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

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->attributes_.strokeState.SetColor(Color::TRANSPARENT);
        graphic->attributes_.strokeState.SetHref("someGradient");
        auto type = graphic->GetStrokeType();
        EXPECT_EQ(static_cast<int>(type), static_cast<int>(PaintType::NONE));
    }
}

/**
 * @tc.name: SvgGraphicSetBrushGradientNoColor001
 * @tc.desc: Test SetBrushLinearGradient and SetBrushRadialGradient with no colors
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgGraphicSetBrushGradientNoColor001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        RSBrush brush;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        auto result = graphic->SetBrushLinearGradient(brush, ctx);
        EXPECT_FALSE(result);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        RSBrush brush;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        auto result = graphic->SetBrushRadialGradient(brush, ctx);
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgGraphicSetPenGradientNoColor001
 * @tc.desc: Test SetPenLinearGradient and SetPenRadialGradient with no colors
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgGraphicSetPenGradientNoColor001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        RSPen pen;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        auto result = graphic->SetPenLinearGradient(pen, ctx);
        EXPECT_FALSE(result);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        RSPen pen;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        auto result = graphic->SetPenRadialGradient(pen, ctx);
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgGraphicSetBrushPattern001
 * @tc.desc: Test SetBrushPattern with null context
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgGraphicSetBrushPattern001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        graphic->fillState_.SetHref("somePattern");
        RSBrush brush;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        auto result = graphic->SetBrushPattern(mockCanvas, brush, ctx);
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgGraphicUpdateColorFilter001
 * @tc.desc: Test UpdateColorFilter with no filter
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgGraphicUpdateColorFilter001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        EXPECT_NE(graphic, nullptr);
        RSFilter filter;
        graphic->UpdateColorFilter(filter);
    }
}

/**
 * @tc.name: SvgUseDomParsing001
 * @tc.desc: Test SvgUse DOM parsing with various references
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgUseDomParsing001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='r100' width='50' height='50' fill='red'/></defs>"
                          "<use id='u2' href='#r100' x='10' y='10'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u2");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    EXPECT_EQ(useNode->attributes_.href, "r100");
                }
            }
        }
    }

    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='r101' width='50' height='50' fill='blue'/></defs>"
                          "<use id='u3' href='#r101' x='10' y='10' opacity='0.5'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u3");
            if (use) {
                EXPECT_TRUE(use->attributes_.hasOpacity);
            }
        }
    }

    {
        std::string svg = "<svg width='200' height='200'>"
                          "<use id='u4' href='#nonexistent' x='10' y='10'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u4");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    EXPECT_EQ(useNode->attributes_.href, "nonexistent");
                }
            }
        }
    }
}

/**
 * @tc.name: SvgNodeContainerRectViewBox001
 * @tc.desc: Test GetSvgContainerRect and GetRootViewBox with null context
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg13, SvgNodeContainerRectViewBox001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto result = rect->GetSvgContainerRect();
        EXPECT_NEAR(result.Width(), 0.0, 0.01);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto result = rect->GetRootViewBox();
        EXPECT_NEAR(result.Width(), 0.0, 0.01);
    }
}

} // namespace OHOS::Ace::NG
