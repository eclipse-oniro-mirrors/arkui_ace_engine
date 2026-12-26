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
#include "core/components_ng/svg/parse/svg_gradient.h"
#include "core/components_ng/svg/parse/svg_image.h"
#include "core/components_ng/svg/parse/svg_svg.h"
#include "core/components_ng/svg/parse/svg_rect.h"
#include "core/components_ng/svg/parse/svg_use.h"
#include "core/components_ng/svg/svg_dom.h"
#include "core/image/image_source_info.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
const std::string GRADIENT_PAD_SVG =
    "<svg height=\"150\" width=\"400\">"
    "<defs><linearGradient id=\"grad-pad\" spreadMethod=\"pad\" "
    "x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"0%\">"
    "<stop offset=\"0%\" style=\"stop-color:rgb(255,255,0);stop-opacity:1\" />"
    "<stop offset=\"100%\" style=\"stop-color:rgb(255,0,0);stop-opacity:1\" />"
    "</linearGradient></defs>"
    "<ellipse cx=\"200\" cy=\"70\" rx=\"85\" ry=\"55\" fill=\"url(#grad-pad)\" /></svg>";

const std::string GRADIENT_REFLECT_SVG =
    "<svg height=\"150\" width=\"400\">"
    "<defs><linearGradient id=\"grad-reflect\" spreadMethod=\"reflect\" "
    "x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"0%\">"
    "<stop offset=\"0%\" style=\"stop-color:rgb(255,255,0);stop-opacity:1\" />"
    "<stop offset=\"100%\" style=\"stop-color:rgb(255,0,0);stop-opacity:1\" />"
    "</linearGradient></defs>"
    "<ellipse cx=\"200\" cy=\"70\" rx=\"85\" ry=\"55\" fill=\"url(#grad-reflect)\" /></svg>";

const std::string GRADIENT_REPEAT_SVG =
    "<svg height=\"150\" width=\"400\">"
    "<defs><linearGradient id=\"grad-repeat\" spreadMethod=\"repeat\" "
    "x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"0%\">"
    "<stop offset=\"0%\" style=\"stop-color:rgb(255,255,0);stop-opacity:1\" />"
    "<stop offset=\"100%\" style=\"stop-color:rgb(255,0,0);stop-opacity:1\" />"
    "</linearGradient></defs>"
    "<ellipse cx=\"200\" cy=\"70\" rx=\"85\" ry=\"55\" fill=\"url(#grad-repeat)\" /></svg>";

const std::string SVG_IMAGE_EMPTY_HREF =
    "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<image id=\"img-empty\" x=\"10\" y=\"10\" width=\"100\" height=\"100\" href=\"\" />"
    "</svg>";

const std::string SVG_IMAGE_ZERO_SIZE =
    "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<image id=\"img-zero\" x=\"10\" y=\"10\" width=\"0\" height=\"0\" href=\"test.png\" />"
    "</svg>";

const std::string SVG_IMAGE_UNKNOWN_SRC =
    "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<image id=\"img-unknown\" x=\"10\" y=\"10\" width=\"100\" height=\"100\" href=\"ftp://unknown/file.png\" />"
    "</svg>";

const std::string SVG_IMAGE_ASSET_SRC =
    "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<image id=\"img-asset\" x=\"10\" y=\"10\" width=\"100\" height=\"100\" href=\"test.png\" />"
    "</svg>";

const std::string SVG_IMAGE_BASE64_SRC =
    "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<image id=\"img-base64\" x=\"10\" y=\"10\" width=\"100\" height=\"100\" "
    "href=\"data:image/png;base64,iVBORw0KGgo=\" />"
    "</svg>";

const std::string SVG_IMAGE_NEGATIVE_SIZE =
    "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<image id=\"img-neg\" x=\"10\" y=\"10\" width=\"-10\" height=\"-10\" href=\"test.png\" />"
    "</svg>";

const std::string SVG_IMAGE_NO_EXT =
    "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<image id=\"img-noext\" x=\"10\" y=\"10\" width=\"100\" height=\"100\" href=\"noextension\" />"
    "</svg>";

const std::string SVG_IMAGE_SVG_FORMAT =
    "<svg width=\"200\" height=\"200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<image id=\"img-svg\" x=\"10\" y=\"10\" width=\"100\" height=\"100\" href=\"test.svg\" />"
    "</svg>";

constexpr float COMPONENT_WIDTH = 200.0f;
constexpr float COMPONENT_HEIGHT = 200.0f;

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

void SetupMockCanvas(Testing::MockCanvas& mockCanvas)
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
RefPtr<SvgImage> GetSvgImageNode(const RefPtr<SvgDom>& svgDom)
{
    if (!svgDom || !svgDom->root_) {
        return nullptr;
    }
    auto svg = AceType::DynamicCast<SvgSvg>(svgDom->root_);
    if (!svg || svg->children_.empty()) {
        return nullptr;
    }
    return AceType::DynamicCast<SvgImage>(svg->children_.at(0));
}
} // namespace

class ParseCoverageNg : public testing::Test {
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
 * @tc.name: SvgImageOnDrawViewportBattery001
 * @tc.desc: Test SvgImage::OnDraw(canvas, viewPort, color) with various href and size conditions
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgImageOnDrawViewportBattery001, TestSize.Level1)
{
    Testing::MockCanvas mockCanvas;

    {
        auto svgDom = ParseSvgDom(SVG_IMAGE_EMPTY_HREF);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgImage = GetSvgImageNode(svgDom);
            EXPECT_NE(svgImage, nullptr);
            if (svgImage) {
                svgImage->OnDraw(mockCanvas, Size(COMPONENT_WIDTH, COMPONENT_HEIGHT), std::nullopt);
            }
        }
    }

    {
        auto svgDom = ParseSvgDom(SVG_IMAGE_ZERO_SIZE);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgImage = GetSvgImageNode(svgDom);
            EXPECT_NE(svgImage, nullptr);
            if (svgImage) {
                svgImage->OnDraw(mockCanvas, Size(COMPONENT_WIDTH, COMPONENT_HEIGHT), std::nullopt);
            }
        }
    }

    {
        auto svgDom = ParseSvgDom(SVG_IMAGE_UNKNOWN_SRC);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgImage = GetSvgImageNode(svgDom);
            EXPECT_NE(svgImage, nullptr);
            if (svgImage) {
                svgImage->OnDraw(mockCanvas, Size(COMPONENT_WIDTH, COMPONENT_HEIGHT), std::nullopt);
            }
        }
    }

    {
        auto svgDom = ParseSvgDom(SVG_IMAGE_ASSET_SRC);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgImage = GetSvgImageNode(svgDom);
            EXPECT_NE(svgImage, nullptr);
            if (svgImage) {
                svgImage->OnDraw(mockCanvas, Size(COMPONENT_WIDTH, COMPONENT_HEIGHT), std::nullopt);
            }
        }
    }
}

/**
 * @tc.name: SvgImageOnDrawViewportBattery001P2
 * @tc.desc: Test SvgImage::OnDraw(canvas, lengthRule) with various href and size conditions
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgImageOnDrawViewportBattery001P2, TestSize.Level1)
{
    Testing::MockCanvas mockCanvas;

    {
        auto svgDom = ParseSvgDom(SVG_IMAGE_EMPTY_HREF);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgImage = GetSvgImageNode(svgDom);
            EXPECT_NE(svgImage, nullptr);
            if (svgImage) {
                SvgLengthScaleRule lengthRule;
                svgImage->OnDraw(mockCanvas, lengthRule);
            }
        }
    }

    {
        auto svgDom = ParseSvgDom(SVG_IMAGE_ZERO_SIZE);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgImage = GetSvgImageNode(svgDom);
            EXPECT_NE(svgImage, nullptr);
            if (svgImage) {
                SvgLengthScaleRule lengthRule;
                svgImage->OnDraw(mockCanvas, lengthRule);
            }
        }
    }

    {
        auto svgDom = ParseSvgDom(SVG_IMAGE_UNKNOWN_SRC);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgImage = GetSvgImageNode(svgDom);
            EXPECT_NE(svgImage, nullptr);
            if (svgImage) {
                SvgLengthScaleRule lengthRule;
                svgImage->OnDraw(mockCanvas, lengthRule);
            }
        }
    }
}

/**
 * @tc.name: SvgImageOnDrawViewportBattery001P3
 * @tc.desc: Test SvgImage::OnDraw(canvas, lengthRule) with asset src and LoadLocalImage for svg format
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgImageOnDrawViewportBattery001P3, TestSize.Level1)
{
    Testing::MockCanvas mockCanvas;

    {
        auto svgDom = ParseSvgDom(SVG_IMAGE_ASSET_SRC);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgImage = GetSvgImageNode(svgDom);
            EXPECT_NE(svgImage, nullptr);
            if (svgImage) {
                SvgLengthScaleRule lengthRule;
                svgImage->OnDraw(mockCanvas, lengthRule);
            }
        }
    }

    {
        auto svgDom = ParseSvgDom(SVG_IMAGE_SVG_FORMAT);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto svgImage = GetSvgImageNode(svgDom);
            EXPECT_NE(svgImage, nullptr);
            if (svgImage) {
                auto data = svgImage->LoadLocalImage("test.svg");
                EXPECT_EQ(data, nullptr);
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicUpdateLineDashBattery001
 * @tc.desc: Test SvgGraphic::UpdateLineDash with various dash array configurations
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgGraphicUpdateLineDashBattery001, TestSize.Level1)
{
    const std::string svgDashEven =
        "<svg width=\"400\" height=\"400\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\">"
        "<line x1=\"10\" x2=\"300\" y1=\"50\" y2=\"50\" stroke=\"blue\" stroke-width=\"4\" "
        "stroke-dasharray=\"10 5\" stroke-dashoffset=\"3\" /></svg>";

    const std::string svgDashOdd =
        "<svg width=\"400\" height=\"400\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\">"
        "<line x1=\"10\" x2=\"300\" y1=\"50\" y2=\"50\" stroke=\"blue\" stroke-width=\"4\" "
        "stroke-dasharray=\"10 5 3\" /></svg>";

    const std::string svgDashEmpty =
        "<svg width=\"400\" height=\"400\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\">"
        "<line x1=\"10\" x2=\"300\" y1=\"50\" y2=\"50\" stroke=\"blue\" stroke-width=\"4\" /></svg>";

    auto container = MockContainer::Current();
    auto backupApiVersion = container->GetCurrentApiTargetVersion();
    Testing::MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));

    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));
    {
        auto svgDom = ParseSvgDom(svgDashEven);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            svgDom->FitViewPort(Size(COMPONENT_WIDTH, COMPONENT_HEIGHT));
            svgDom->root_->Draw(mockCanvas, Size(COMPONENT_WIDTH, COMPONENT_HEIGHT), std::nullopt);
        }
    }

    {
        auto svgDom = ParseSvgDom(svgDashOdd);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            svgDom->FitViewPort(Size(COMPONENT_WIDTH, COMPONENT_HEIGHT));
            svgDom->root_->Draw(mockCanvas, Size(COMPONENT_WIDTH, COMPONENT_HEIGHT), std::nullopt);
        }
    }

    {
        auto svgDom = ParseSvgDom(svgDashEmpty);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            svgDom->FitViewPort(Size(COMPONENT_WIDTH, COMPONENT_HEIGHT));
            svgDom->root_->Draw(mockCanvas, Size(COMPONENT_WIDTH, COMPONENT_HEIGHT), std::nullopt);
        }
    }
    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: SvgGraphicUpdateLineDashBattery001P2
 * @tc.desc: Test SvgGraphic::UpdateLineDash under API 13 with even dash array and huge dash array
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgGraphicUpdateLineDashBattery001P2, TestSize.Level1)
{
    const std::string svgDashEven =
        "<svg width=\"400\" height=\"400\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\">"
        "<line x1=\"10\" x2=\"300\" y1=\"50\" y2=\"50\" stroke=\"blue\" stroke-width=\"4\" "
        "stroke-dasharray=\"10 5\" stroke-dashoffset=\"3\" /></svg>";

    auto container = MockContainer::Current();
    auto backupApiVersion = container->GetCurrentApiTargetVersion();
    Testing::MockCanvas mockCanvas;
    ON_CALL(mockCanvas, AttachBrush(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachBrush()).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, AttachPen(testing::_)).WillByDefault(testing::ReturnRef(mockCanvas));
    ON_CALL(mockCanvas, DetachPen()).WillByDefault(testing::ReturnRef(mockCanvas));

    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_THIRTEEN));
    {
        auto svgDom = ParseSvgDom(svgDashEven);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            svgDom->FitViewPort(Size(COMPONENT_WIDTH, COMPONENT_HEIGHT));
            svgDom->root_->Draw(mockCanvas, Size(COMPONENT_WIDTH, COMPONENT_HEIGHT), std::nullopt);
        }
    }

    {
        std::string dashValues;
        for (int i = 0; i < 1025; ++i) {
            if (i > 0) {
                dashValues += " ";
            }
            dashValues += "1";
        }
        std::string svgDashHuge =
            "<svg width=\"400\" height=\"400\" version=\"1.1\" xmlns=\"http://www.w3.org/2000/svg\">"
            "<line x1=\"10\" x2=\"300\" y1=\"50\" y2=\"50\" stroke=\"blue\" stroke-width=\"4\" "
            "stroke-dasharray=\"" + dashValues + "\" /></svg>";

        auto svgDom = ParseSvgDom(svgDashHuge);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            svgDom->FitViewPort(Size(COMPONENT_WIDTH, COMPONENT_HEIGHT));
            svgDom->root_->Draw(mockCanvas, Size(COMPONENT_WIDTH, COMPONENT_HEIGHT), std::nullopt);
        }
    }

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: SvgNodeNullRefNodeBattery001
 * @tc.desc: Test OnClipPath, OnFilter, OnMask with valid context but non-existent refNode
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgNodeNullRefNodeBattery001, TestSize.Level1)
{
    Testing::MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                rect->hrefClipPath_ = "nonexistent_clip";
                Size viewPort(100, 100);
                rect->OnClipPath(mockCanvas, viewPort);
                EXPECT_EQ(rect->hrefClipPath_, "nonexistent_clip");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                rect->hrefClipPath_ = "nonexistent_clip";
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgCoordinateSystemContext ctx(containerRect, viewPort);
                rect->OnClipPath(mockCanvas, ctx);
                EXPECT_EQ(rect->hrefClipPath_, "nonexistent_clip");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeNullRefNodeBattery001P2
 * @tc.desc: Test OnFilter with viewPort and context overloads but non-existent refNode
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgNodeNullRefNodeBattery001P2, TestSize.Level1)
{
    Testing::MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                rect->hrefFilterId_ = "nonexistent_filter";
                Size viewPort(100, 100);
                rect->OnFilter(mockCanvas, viewPort);
                EXPECT_EQ(rect->hrefFilterId_, "nonexistent_filter");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r4' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r4");
            if (rect) {
                rect->hrefFilterId_ = "nonexistent_filter";
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgCoordinateSystemContext ctx(containerRect, viewPort);
                rect->OnFilter(mockCanvas, ctx);
                EXPECT_EQ(rect->hrefFilterId_, "nonexistent_filter");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeNullRefNodeBattery001P3
 * @tc.desc: Test OnMask with viewPort and context overloads but non-existent refNode
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgNodeNullRefNodeBattery001P3, TestSize.Level1)
{
    Testing::MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r5' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r5");
            if (rect) {
                rect->hrefMaskId_ = "nonexistent_mask";
                Size viewPort(100, 100);
                rect->OnMask(mockCanvas, viewPort);
                EXPECT_EQ(rect->hrefMaskId_, "nonexistent_mask");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r6' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r6");
            if (rect) {
                rect->hrefMaskId_ = "nonexistent_mask";
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgCoordinateSystemContext ctx(containerRect, viewPort);
                rect->OnMask(mockCanvas, ctx);
                EXPECT_EQ(rect->hrefMaskId_, "nonexistent_mask");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeDrawNullContextBattery001
 * @tc.desc: Test Draw with null svgContext at end of function
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgNodeDrawNullContextBattery001, TestSize.Level1)
{
    Testing::MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        node->Draw(mockCanvas, viewPort, color);
        EXPECT_FALSE(node->isDrawing_);
    }
}

/**
 * @tc.name: SvgUseAsPathBattery001
 * @tc.desc: Test SvgUse::AsPath with null context, empty href, and cache
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgUseAsPathBattery001, TestSize.Level1)
{
    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        Size viewPort(100, 100);
        auto path = useNode->AsPath(viewPort);
        EXPECT_FALSE(path.IsValid());
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u1'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u1");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    Size viewPort(100, 100);
                    auto path = use->AsPath(viewPort);
                    EXPECT_FALSE(path.IsValid());
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseAsPathBattery001P2
 * @tc.desc: Test SvgUse::AsPath with nonexistent href and path cache
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgUseAsPathBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u2' href='#nonexistent'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u2");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    Size viewPort(100, 100);
                    auto path = use->AsPath(viewPort);
                    EXPECT_FALSE(path.IsValid());
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><rect id='sym1' width='50' height='50'/></defs>"
                          "<use id='u3' href='#sym1'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u3");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    Size viewPort(100, 100);
                    auto path1 = use->AsPath(viewPort);
                    auto path2 = use->AsPath(viewPort);
                    EXPECT_TRUE(use->sizePathCacheKey_.has_value());
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseAsPathLengthRuleBattery001
 * @tc.desc: Test SvgUse::AsPath(lengthRule) with null context, empty href
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgUseAsPathLengthRuleBattery001, TestSize.Level1)
{
    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        auto path = useNode->AsPath(rule);
        EXPECT_FALSE(path.IsValid());
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u1'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u1");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    Rect containerRect(0, 0, 100, 100);
                    Size viewPort(100, 100);
                    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                    auto path = use->AsPath(rule);
                    EXPECT_FALSE(path.IsValid());
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseApplyOpacityBattery001
 * @tc.desc: Test SvgUse::ApplyOpacity with hasOpacity=false and hasOpacity=true
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgUseApplyOpacityBattery001, TestSize.Level1)
{
    Testing::MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->attributes_.hasOpacity = false;
        useNode->ApplyOpacity(mockCanvas);
        EXPECT_FALSE(useNode->attributes_.hasOpacity);
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->attributes_.hasOpacity = true;
        useNode->attributes_.opacity = 0.5;
        useNode->ApplyOpacity(mockCanvas);
        EXPECT_TRUE(useNode->attributes_.hasOpacity);
        EXPECT_NEAR(useNode->attributes_.opacity, 0.5, 0.01);
    }
}

/**
 * @tc.name: SvgUseOnDrawBattery001
 * @tc.desc: Test SvgUse::OnDraw with null context, empty href
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgUseOnDrawBattery001, TestSize.Level1)
{
    Testing::MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->attributes_.href = "someId";
        Size layout(100, 100);
        std::optional<Color> color = std::nullopt;
        useNode->OnDraw(mockCanvas, layout, color);
        EXPECT_EQ(useNode->attributes_.href, "someId");
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u1'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u1");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    Size layout(100, 100);
                    std::optional<Color> color = std::nullopt;
                    use->OnDraw(mockCanvas, layout, color);
                    EXPECT_TRUE(use->attributes_.href.empty());
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseOnDrawBattery001P2
 * @tc.desc: Test SvgUse::OnDraw(canvas, lengthRule) with null context and empty href
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgUseOnDrawBattery001P2, TestSize.Level1)
{
    Testing::MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->attributes_.href = "someId";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        useNode->OnDraw(mockCanvas, rule);
        EXPECT_EQ(useNode->attributes_.href, "someId");
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u2");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    Rect containerRect(0, 0, 100, 100);
                    Size viewPort(100, 100);
                    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                    use->OnDraw(mockCanvas, rule);
                    EXPECT_TRUE(use->attributes_.href.empty());
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseParseAttrBattery001
 * @tc.desc: Test SvgUse::ParseAndSetSpecializedAttr with various attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgUseParseAttrBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u1' viewBox=''/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u2' href='#sym1' viewBox='0 0 50 50'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u2");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    EXPECT_EQ(use->useAttr_.viewBox.Width(), 50.0);
                    EXPECT_EQ(use->useAttr_.viewBox.Height(), 50.0);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u3' viewBox='0 0 50'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgUseParseAttrBattery001P2
 * @tc.desc: Test SvgUse::ParseAndSetSpecializedAttr with unknown attr, automirror and x/y attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgUseParseAttrBattery001P2, TestSize.Level1)
{
    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        auto result = useNode->ParseAndSetSpecializedAttr("unknown_attr", "value");
        EXPECT_FALSE(result);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u4' automirror='true'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u4");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    EXPECT_TRUE(use->useAttr_.autoMirror);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<use id='u5' href='#sym1' x='10' y='20'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u5");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    EXPECT_NEAR(use->useAttr_.x.Value(), 10.0, 0.01);
                    EXPECT_NEAR(use->useAttr_.y.Value(), 20.0, 0.01);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgUseAttributeScopeBattery001
 * @tc.desc: Test AttributeScope constructor and destructor
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgUseAttributeScopeBattery001, TestSize.Level1)
{
    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        {
            SvgUse::AttributeScope scope(node);
            EXPECT_EQ(node->nodeId_.empty(), true);
        }
        EXPECT_EQ(node->nodeId_.empty(), true);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><rect id='sym1' width='50' height='50' fill='red'/></defs>"
                          "<use id='u1' href='#sym1'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u1");
            if (useNode) {
                auto use = AceType::DynamicCast<SvgUse>(useNode);
                if (use) {
                    Size viewPort(100, 100);
                    auto path = use->AsPath(viewPort);
                    EXPECT_TRUE(use->sizePathCacheKey_.has_value());
                }
            }
        }
    }
}

/**
 * @tc.name: SvgNodeConvertDimensionBattery001
 * @tc.desc: Test ConvertDimensionToPx with different unit types
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgNodeConvertDimensionBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                Dimension pxDim(50.0, DimensionUnit::PX);
                Size viewPort(200, 200);
                auto result = rect->ConvertDimensionToPx(pxDim, viewPort, SvgLengthType::HORIZONTAL);
                EXPECT_NEAR(result, 50.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                Dimension pctDim(0.5, DimensionUnit::PERCENT);
                Size viewPort(200, 300);
                auto result = rect->ConvertDimensionToPx(pctDim, viewPort, SvgLengthType::HORIZONTAL);
                EXPECT_NEAR(result, 100.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                Dimension pctDim(0.5, DimensionUnit::PERCENT);
                Size viewPort(200, 300);
                auto result = rect->ConvertDimensionToPx(pctDim, viewPort, SvgLengthType::VERTICAL);
                EXPECT_NEAR(result, 150.0, 0.01);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeConvertDimensionBattery001P2
 * @tc.desc: Test ConvertDimensionToPx with scalar base dimension and VP unit
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgNodeConvertDimensionBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r4' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r4");
            if (rect) {
                Dimension pctDim(0.25, DimensionUnit::PERCENT);
                auto result = rect->ConvertDimensionToPx(pctDim, 200.0);
                EXPECT_NEAR(result, 50.0, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r5' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r5");
            if (rect) {
                Dimension pxDim(75.0, DimensionUnit::PX);
                auto result = rect->ConvertDimensionToPx(pxDim, 200.0);
                EXPECT_NEAR(result, 75.0, 0.01);
            }
        }
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        Dimension vpDim(50.0, DimensionUnit::VP);
        auto result = node->ConvertDimensionToPx(vpDim, 200.0);
        EXPECT_NEAR(result, 0.0, 0.01);
    }
}

/**
 * @tc.name: SvgNodeRegionBattery001
 * @tc.desc: Test GetRegionLength and GetRegionPosition with different length types
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgNodeRegionBattery001, TestSize.Level1)
{
    std::string svg = "<svg width='100' height='100'>"
                      "<rect id='r1' x='10' y='10' width='80' height='80'/></svg>";
    auto svgDom = ParseSvgDom(svg);
    EXPECT_NE(svgDom, nullptr);
    if (svgDom) {
        auto rect = FindNodeById(svgDom->root_, "r1");
        if (rect) {
            Rect containerRect(0, 0, 200, 300);
            Size viewPort(400, 600);
            SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);

            {
                Dimension dim(0.5, DimensionUnit::PERCENT);
                auto len = rect->GetRegionLength(dim, rule, SvgLengthType::HORIZONTAL);
                EXPECT_NEAR(len, 200.0, 0.01);
            }

            {
                Dimension dim(0.5, DimensionUnit::PERCENT);
                auto len = rect->GetRegionLength(dim, rule, SvgLengthType::VERTICAL);
                EXPECT_NEAR(len, 300.0, 0.01);
            }

            {
                Dimension dim(1.0, DimensionUnit::PERCENT);
                auto len = rect->GetRegionLength(dim, rule, SvgLengthType::OTHER);
                double expected = std::sqrt(400.0 * 400.0 + 600.0 * 600.0) / (2.0 * std::sqrt(2.0f));
                EXPECT_NEAR(len, expected, 1.0);
            }

            {
                Dimension dim(0.5, DimensionUnit::PERCENT);
                auto pos = rect->GetRegionPosition(dim, rule, SvgLengthType::HORIZONTAL);
                EXPECT_NEAR(pos, 200.0, 0.01);
            }

            {
                Dimension dim(0.5, DimensionUnit::PERCENT);
                auto pos = rect->GetRegionPosition(dim, rule, SvgLengthType::OTHER);
                EXPECT_NEAR(pos, 0.0, 0.01);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeApplyTransformBattery001
 * @tc.desc: Test ApplyTransform with empty and non-empty transformVec
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgNodeApplyTransformBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                RSRecordingPath path;
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                rect->ApplyTransform(path, rule);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "transform='translate(10,20)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                EXPECT_FALSE(rect->attributes_.transformVec.empty());
                RSRecordingPath path;
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                rect->ApplyTransform(path, rule);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeGetUsrConfigVersionBattery001
 * @tc.desc: Test GetUsrConfigVersion with null and valid context
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgNodeGetUsrConfigVersionBattery001, TestSize.Level1)
{
    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        auto version = node->GetUsrConfigVersion();
        EXPECT_EQ(version, 0u); // SVG_FEATURE_SUPPORT_UNDEFINE = 0
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto version = rect->GetUsrConfigVersion();
                (void)version; // Suppress unused variable warning
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicSetStrokeGradientStyleBattery001
 * @tc.desc: Test SetStrokeGradientStyle with null gradient and empty colors
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg, SvgGraphicSetStrokeGradientStyleBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->SetStrokeGradientStyle(1.0);
        EXPECT_FALSE(graphic->attributes_.strokeState.GetGradient().has_value());
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        OHOS::Ace::Gradient gradient;
        graphic->attributes_.strokeState.SetGradient(gradient);
        graphic->SetStrokeGradientStyle(1.0);
        EXPECT_TRUE(graphic->attributes_.strokeState.GetGradient().has_value());
    }
}

} // namespace OHOS::Ace::NG
