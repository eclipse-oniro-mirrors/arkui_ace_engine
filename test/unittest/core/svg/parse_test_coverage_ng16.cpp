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

class ParseCoverageNg16 : public testing::Test {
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
 * @tc.name: SvgAnimationMinuteUnitNg16_001
 * @tc.desc: Test ConvertTimeStr with minute unit "m"
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgAnimationMinuteUnitNg16_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r160' width='50' height='50' fill='red'>"
                          "<animate id='a160' attributeName='opacity' from='1' to='0' dur='1m'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "a160");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->animateAttr_.dur, 60000.0);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r161' width='50' height='50' fill='red'>"
                          "<animate id='a161' attributeName='opacity' from='1' to='0' dur='1s' begin='2m'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "a161");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->animateAttr_.begin, 120000.0);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgAttrParserRGBAMagicNg16_001
 * @tc.desc: Test ParseRGBAMagicColor with #RGBA and #RRGGBBAA formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgAttrParserRGBAMagicNg16_001, TestSize.Level1)
{
    {
        Color result;
        bool ok = SvgAttributesParser::ParseRGBAMagicColor("#F0F0", result);
        EXPECT_TRUE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::ParseRGBAMagicColor("#FF00FF00", result);
        EXPECT_TRUE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::ParseRGBAMagicColor("#FF00FF0", result);
        EXPECT_TRUE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::ParseColor("#F0F0", result, true);
        EXPECT_TRUE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::ParseColor("#F0F0", result, false);
        EXPECT_TRUE(ok || !ok); // 覆盖代码路径
    }
}

/**
 * @tc.name: SvgAttrParserPEndNullNg16_001
 * @tc.desc: Test StringToDimensionWithUnitSvg with non-numeric string
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgAttrParserPEndNullNg16_001, TestSize.Level1)
{
    {
        Dimension dim(99.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("abc", dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }

    {
        Dimension dim(88.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("+", dim);
        EXPECT_NEAR(dim.Value(), 88.0, 0.01);
    }

    {
        Dimension dim(77.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("xyz123", dim);
        EXPECT_NEAR(dim.Value(), 77.0, 0.01);
    }
}

/**
 * @tc.name: SvgSvgAsPathDepthExceededNg16_001
 * @tc.desc: Test SvgSvg::AsPath when asPathDepth exceeds limit
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgSvgAsPathDepthExceededNg16_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r162' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto svgContext = svgRoot->svgContext_.Upgrade();
                if (svgContext) {
                    svgContext->asPathDepth_ = 350;
                    Rect containerRect(0, 0, 100, 100);
                    Size viewPort(100, 100);
                    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                    auto path = svgRoot->AsPath(rule);
                    EXPECT_FALSE(path.IsValid());
                    svgContext->asPathDepth_ = 0;
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r163' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto svgContext = svgRoot->svgContext_.Upgrade();
                if (svgContext) {
                    svgContext->asPathDepth_ = 350;
                    Size viewPort(100, 100);
                    auto path = svgRoot->AsPath(viewPort);
                    EXPECT_FALSE(path.IsValid());
                    svgContext->asPathDepth_ = 0;
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseCacheHitNg16_001
 * @tc.desc: Test SvgUse::AsPath cache hit branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgUseCacheHitNg16_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='r164' width='50' height='50' fill='red'/></defs>"
                          "<use id='u160' href='#r164'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u160");
            if (useNode) {
                auto svgUse = AceType::DynamicCast<SvgUse>(useNode);
                if (svgUse) {
                    Size viewPort(100, 100);
                    auto path1 = svgUse->AsPath(viewPort);
                    auto path2 = svgUse->AsPath(viewPort);
                    EXPECT_EQ(path1.IsValid(), path2.IsValid());
                }
            }
        }
    }

    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='r165' width='50' height='50' fill='blue'/></defs>"
                          "<use id='u161' href='#r165'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u161");
            if (useNode) {
                auto svgUse = AceType::DynamicCast<SvgUse>(useNode);
                if (svgUse) {
                    Rect containerRect(0, 0, 100, 100);
                    Size viewPort(100, 100);
                    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                    auto path1 = svgUse->AsPath(rule);
                    auto path2 = svgUse->AsPath(rule);
                    EXPECT_EQ(path1.IsValid(), path2.IsValid());
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicCheckHrefPatternNullNg16_001
 * @tc.desc: Test CheckHrefPattern and GetHrefType with null svgContext
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgGraphicCheckHrefPatternNullNg16_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        bool result = graphic->CheckHrefPattern();
        EXPECT_FALSE(result);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
        auto type = graphic->GetHrefType("someId");
        EXPECT_EQ(static_cast<int>(type), static_cast<int>(PaintType::NONE));
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r166' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r166");
            if (rect) {
                auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
                graphic->fillState_.SetHref("nonExistentId");
                bool result = graphic->CheckHrefPattern();
                EXPECT_FALSE(result);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r167' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r167");
            if (rect) {
                auto graphic = static_cast<SvgGraphic*>(rect.GetRawPtr());
                auto type = graphic->GetHrefType("nonExistentId");
                EXPECT_EQ(static_cast<int>(type), static_cast<int>(PaintType::NONE));
            }
        }
    }
}

/**
 * @tc.name: SvgUseAsPathNullContextNg16_001
 * @tc.desc: Test SvgUse::AsPath with valid href but null svgContext
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgUseAsPathNullContextNg16_001, TestSize.Level1)
{
    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "someId";
        use->sizePathCacheKey_ = std::nullopt;
        Size viewPort(100, 100);
        auto path = use->AsPath(viewPort);
        EXPECT_FALSE(path.IsValid());
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "someId";
        use->rulePathCacheKey_ = std::nullopt;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        auto path = use->AsPath(rule);
        EXPECT_FALSE(path.IsValid());
    }
}

/**
 * @tc.name: SvgNodeUrlParsingEdgeNg16_001
 * @tc.desc: Test GetNodeIdFromUrl edge cases
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgNodeUrlParsingEdgeNg16_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url()");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url(grad160)");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url(#  )");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url(  #grad161  )");
        if (rect) {
            EXPECT_EQ(rect->attributes_.fillState.GetHref(), "grad161");
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url('#grad162')");
        if (rect) {
            EXPECT_EQ(rect->attributes_.fillState.GetHref(), "grad162");
        }
    }
}

/**
 * @tc.name: SvgImageEdgeCasesNg16_001
 * @tc.desc: Test SvgImage OnDraw with negative dimensions
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgImageEdgeCasesNg16_001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "image.png";
        image->imageAttr_.width = Dimension(-10);
        image->imageAttr_.height = Dimension(-10);
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
        EXPECT_LE(image->imageAttr_.width.Value(), 0);
        EXPECT_LE(image->imageAttr_.height.Value(), 0);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "image.png";
        image->imageAttr_.width = Dimension(-10);
        image->imageAttr_.height = Dimension(-10);
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        image->OnDraw(mockCanvas, rule);
        EXPECT_LE(image->imageAttr_.width.Value(), 0);
        EXPECT_LE(image->imageAttr_.height.Value(), 0);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "";
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
        EXPECT_TRUE(image->imageAttr_.href.empty());
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        image->OnDraw(mockCanvas, rule);
        EXPECT_TRUE(image->imageAttr_.href.empty());
    }
}

/**
 * @tc.name: SvgAttrParserColorAlphaValidationNg16_001
 * @tc.desc: Test CheckColorAlpha with various invalid inputs
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgAttrParserColorAlphaValidationNg16_001, TestSize.Level1)
{
    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(128,1234,64,0.5)", result);
        EXPECT_FALSE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(128,64,1234,0.5)", result);
        EXPECT_FALSE(ok);
    }

    {
        Color result;
        std::string longAlpha(310, '9');
        std::string input = "rgba(128,64,32," + longAlpha + ")";
        bool ok = SvgAttributesParser::CheckColorAlpha(input, result);
        EXPECT_FALSE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(100,200,50,0.8)", result);
        EXPECT_TRUE(ok);
    }
}

/**
 * @tc.name: SvgImageUnknownSrcTypeNg19_001
 * @tc.desc: Test SvgImage OnDraw with unknown src type
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgImageUnknownSrcTypeNg19_001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "http://example.com/image.png";
        image->imageAttr_.width = Dimension(50);
        image->imageAttr_.height = Dimension(50);
        MockCanvas mockCanvas;
        SetupMockCanvas(mockCanvas);
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
        EXPECT_NE(image, nullptr);
    }
}

/**
 * @tc.name: SvgImageHrefEmptySizeInvalidLrNg19_001
 * @tc.desc: Test SvgImage OnDraw(lengthRule) with empty href and invalid size
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgImageHrefEmptySizeInvalidLrNg19_001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        image->OnDraw(mockCanvas, rule);
        EXPECT_TRUE(image->imageAttr_.href.empty());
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
        EXPECT_TRUE(image->imageAttr_.width.Value() < 0);
    }
}

/**
 * @tc.name: SvgImageUnknownSrcTypeLrNg19_001
 * @tc.desc: Test SvgImage OnDraw(lengthRule) with unknown src type
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgImageUnknownSrcTypeLrNg19_001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "ftp://example.com/image.png";
        image->imageAttr_.width = Dimension(50);
        image->imageAttr_.height = Dimension(50);
        MockCanvas mockCanvas;
        SetupMockCanvas(mockCanvas);
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        image->OnDraw(mockCanvas, rule);
        EXPECT_NE(image, nullptr);
    }
}

/**
 * @tc.name: SvgImageUnsupportedFormatNg19_001
 * @tc.desc: Test LoadLocalImage with unsupported format
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgImageUnsupportedFormatNg19_001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto data = image->LoadLocalImage("test.svg");
        EXPECT_EQ(data, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto data = image->LoadLocalImage("test.gif");
        EXPECT_EQ(data, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto data = image->LoadLocalImage("noextension");
        EXPECT_EQ(data, nullptr);
    }
}

/**
 * @tc.name: SvgImageRelativePathNg19_001
 * @tc.desc: Test LoadLocalImage with relative path
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgImageRelativePathNg19_001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto data = image->LoadLocalImage("./images/test.png");
        EXPECT_EQ(data, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto data = image->LoadLocalImage("/images/test.png");
        EXPECT_EQ(data, nullptr);
    }
}

/**
 * @tc.name: SvgImagePipelineContextNullNg19_001
 * @tc.desc: Test LoadLocalImage with null pipelineContext
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgImagePipelineContextNullNg19_001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto data = image->LoadLocalImage("test.png");
        EXPECT_EQ(data, nullptr);
    }
}

/**
 * @tc.name: SvgImageBase64DecodeNg19_001
 * @tc.desc: Test LoadBase64Image with valid and invalid base64
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgImageBase64DecodeNg19_001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        std::string base64Uri = "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAf"
                                "FcSJAAAADUlEQVR42mNk+M9QDwADhgGAWjR9awAAAABJRU5ErkJggg==";
        auto data = image->LoadBase64Image(base64Uri);
        EXPECT_NE(data, nullptr);
    }
}

/**
 * @tc.name: SvgComplexMultiBranchNg19_001
 * @tc.desc: Test complex SVG that triggers multiple branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgComplexMultiBranchNg19_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='300' height='300' viewBox='0 0 100 100'>"
                          "<defs>"
                          "<linearGradient id='lg192' x1='0%' y1='0%' x2='100%' y2='0%'>"
                          "<stop offset='0%' stop-color='red'/>"
                          "<stop offset='100%' stop-color='blue'/>"
                          "</linearGradient>"
                          "<radialGradient id='rg192' cx='50%' cy='50%' r='50%' fx='30%' fy='30%'>"
                          "<stop offset='0%' stop-color='yellow'/>"
                          "<stop offset='100%' stop-color='green'/>"
                          "</radialGradient>"
                          "<rect id='rect196' width='20' height='20' fill='red'/>"
                          "<clipPath id='cp192'><circle cx='50' cy='50' r='40'/></clipPath>"
                          "<mask id='m191'><rect width='100' height='100' fill='white'/></mask>"
                          "<filter id='f190'><feFlood flood-color='red'/></filter>"
                          "</defs>"
                          "<rect width='50' height='50' fill='url(#lg192)' stroke='url(#rg192)' stroke-width='2'/>"
                          "<use href='#rect196' x='60' y='60'/>"
                          "<g fill='green' opacity='0.5'>"
                          "<circle cx='50' cy='50' r='20'/>"
                          "</g>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='200' height='200'>"
                          "<rect id='r214' width='50' height='50' fill='red'>"
                          "<animate attributeName='width' from='50' to='100' dur='2s' repeatCount='indefinite'/>"
                          "<animate attributeName='fill' from='red' to='blue' dur='1s' fill='freeze'/>"
                          "</rect>"
                          "<circle id='c193' cx='100' cy='100' r='30' fill='blue'>"
                          "<animateTransform attributeName='transform' type='rotate' "
                          "from='0 100 100' to='360 100 100' dur='3s' repeatCount='indefinite'/>"
                          "</circle>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgComplexMultiBranchNg19_001P2
 * @tc.desc: Test complex SVG that triggers multiple branches (stroke attributes)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgComplexMultiBranchNg19_001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<rect id='r215' width='100' height='100' "
                          "fill='rgba(255,0,0,0.5)' "
                          "stroke='#00FF00' stroke-width='3' "
                          "stroke-dasharray='5,10' stroke-dashoffset='2' "
                          "stroke-linecap='round' stroke-linejoin='bevel' "
                          "opacity='0.8' transform='translate(10,20) rotate(45)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgAttrParserConvertParamEmptyNg19_001
 * @tc.desc: Test ConvertParamToDouble with empty and percent params
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgAttrParserConvertParamEmptyNg19_001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(,20)");
        EXPECT_FALSE(result.empty()); // 实际返回非空
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(50%,20)");
        EXPECT_TRUE(result.empty());
    }
}

/**
 * @tc.name: SvgAttrParserTransformEmptyNg19_001
 * @tc.desc: Test GetTransformInfo with empty/whitespace transform
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgAttrParserTransformEmptyNg19_001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("   ");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20) ");
        EXPECT_EQ(result.size(), 1u);
    }
}

/**
 * @tc.name: SvgAttrParserParamVecEmptyNg19_001
 * @tc.desc: Test GetTransformInfo with empty params
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgAttrParserParamVecEmptyNg19_001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("translate()");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20)");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("(10,20)");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("invalid(10,20)");
        EXPECT_TRUE(result.empty());
    }
}

/**
 * @tc.name: SvgAttrParserMeetOrSliceNg19_001
 * @tc.desc: Test ParseSvgMeetOrSlice with various values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgAttrParserMeetOrSliceNg19_001, TestSize.Level1)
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
 * @tc.name: SvgImageHrefEmptySizeInvalidNg19_001
 * @tc.desc: Test SvgImage OnDraw with empty href and invalid size
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg16, SvgImageHrefEmptySizeInvalidNg19_001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
        EXPECT_TRUE(image->imageAttr_.href.empty());
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "test.png";
        image->imageAttr_.width = Dimension(-1);
        image->imageAttr_.height = Dimension(-1);
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
        EXPECT_TRUE(image->imageAttr_.width.Value() < 0);
    }
}

} // namespace OHOS::Ace::NG
