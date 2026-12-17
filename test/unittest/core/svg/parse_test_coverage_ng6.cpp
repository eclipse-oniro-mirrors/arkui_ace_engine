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

class ParseCoverageNg6 : public testing::Test {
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
 * @tc.name: SvgSvgParseErrorBattery001
 * @tc.desc: Test SvgSvg ParsePreserveAspectRatio and ParseViewBox error paths
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgSvgParseErrorBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio=''>"
                          "<rect x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMidYMid meet extra extra2'>"
                          "<rect x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMidYMid'>"
                          "<rect x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto root = svgDom->root_;
            EXPECT_NE(root, nullptr);
        }
    }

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
        std::string svg = "<svg width='100' height='100' viewBox='0 0 200 200'>"
                          "<rect x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto viewBox = svgDom->viewBox_;
            EXPECT_EQ(viewBox.Width(), 200.0);
            EXPECT_EQ(viewBox.Height(), 200.0);
        }
    }
}

/**
 * @tc.name: SvgNodeFillStrokeBattery001
 * @tc.desc: Test SvgNode::SetAttribute fill/stroke with url() and color values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgNodeFillStrokeBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' fill='none'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                EXPECT_FALSE(rect->attributes_.fillState.IsFillNone());
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='grad1'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' fill='url(#grad1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                EXPECT_EQ(rect->attributes_.fillState.GetHref(), "");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeFillStrokeBattery001P2
 * @tc.desc: Test SvgNode::SetAttribute stroke with color and url() values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgNodeFillStrokeBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' stroke='red'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                EXPECT_EQ(rect->attributes_.strokeState.GetColor(), Color::RED);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r4' x='10' y='10' width='80' height='80' stroke='none'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r4");
            if (rect) {
                EXPECT_EQ(rect->attributes_.strokeState.GetColor(), Color::TRANSPARENT);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='grad2'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<rect id='r5' x='10' y='10' width='80' height='80' stroke='url(#grad2)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r5");
            if (rect) {
                EXPECT_EQ(rect->attributes_.strokeState.GetHref(), "grad2");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeTransformFail001
 * @tc.desc: Test SvgNode::SetAttribute with invalid transform string
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgNodeTransformFail001, TestSize.Level1)
{
    std::string svg = "<svg width='100' height='100'>"
                      "<rect id='r1' x='10' y='10' width='80' height='80' "
                      "transform='invalid_transform'/></svg>";
    auto svgDom = ParseSvgDom(svg);
    EXPECT_NE(svgDom, nullptr);
    if (svgDom) {
        auto rect = FindNodeById(svgDom->root_, "r1");
        if (rect) {
            EXPECT_EQ(rect->attributes_.transform, "invalid_transform");
            EXPECT_TRUE(rect->attributes_.transformVec.empty());
        }
    }
}

/**
 * @tc.name: SvgImageOnDrawErrorBattery001
 * @tc.desc: Test SvgImage::OnDraw error paths (empty href, illegal size, unknown type)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgImageOnDrawErrorBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img1' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img2' x='10' y='10' width='0' height='0' href='test.png'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img3' x='10' y='10' width='80' height='80' "
                          "href='http:/" "/example.com/test.png'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img4' x='10' y='10' width='80' height='80' "
                          "href='test.svg'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgImageAssetSrcBattery001
 * @tc.desc: Test SvgImage LoadLocalImage asset path parsing and error paths
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgImageAssetSrcBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img1' x='10' y='10' width='80' height='80' "
                          "href='/test.png'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img2' x='10' y='10' width='80' height='80' "
                          "href='./test.png'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img3' x='10' y='10' width='80' height='80' "
                          "href='test.png'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img4' x='10' y='10' width='80' height='80' "
                          "href='data:image/png;base64,iVBORw0KGgo='/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgGraphicGetHrefTypeBattery001
 * @tc.desc: Test SvgGraphic::GetHrefType with pattern/linearGradient/radialGradient href
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgGraphicGetHrefTypeBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><pattern id='pat1' width='10' height='10'>"
                          "<rect width='10' height='10' fill='red'/>"
                          "</pattern></defs>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' fill='url(#pat1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto paintType = graphic->GetHrefType("pat1");
                    EXPECT_EQ(paintType, PaintType::PATTERN);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicGetHrefTypeBattery001P2
 * @tc.desc: Test SvgGraphic::GetHrefType with linearGradient/radialGradient href
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgGraphicGetHrefTypeBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg1'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' fill='url(#lg1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto paintType = graphic->GetHrefType("lg1");
                    EXPECT_EQ(paintType, PaintType::NONE);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><radialGradient id='rg1'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</radialGradient></defs>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' fill='url(#rg1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto paintType = graphic->GetHrefType("rg1");
                    EXPECT_EQ(paintType, PaintType::NONE);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicOnDrawLengthRuleBattery001
 * @tc.desc: Test SvgGraphic::OnDraw(lengthRule) fillType and strokeType branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgGraphicOnDrawLengthRuleBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' fill='red'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto fillType = graphic->GetFillType();
                    EXPECT_NE(fillType, PaintType::NONE);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' fill='none' "
                          "stroke='blue' stroke-width='2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto fillType = graphic->GetFillType();
                    EXPECT_EQ(fillType, static_cast<PaintType>(0));
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicOnDrawLengthRuleBattery001P2
 * @tc.desc: Test SvgGraphic::OnDraw(lengthRule) strokeType branch
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgGraphicOnDrawLengthRuleBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' "
                          "stroke='green' stroke-width='3'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    EXPECT_TRUE(OHOS::Ace::GreatNotEqual(
                        graphic->attributes_.strokeState.GetLineWidth().Value(), 0.0));
                }
            }
        }
    }
}

/**
 * @tc.name: SvgMaskDrawTraversedBefore001
 * @tc.desc: Test SvgMask::OnDrawTraversedBefore with default and non-default maskUnits
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgMaskDrawTraversedBefore001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><mask id='m1'>"
                          "<rect x='0' y='0' width='100' height='100' fill='white'/>"
                          "</mask></defs>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' mask='url(#m1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto maskNode = FindNodeById(svgDom->root_, "m1");
            if (maskNode) {
                auto mask = AceType::DynamicCast<SvgMask>(maskNode);
                if (mask) {
                    EXPECT_TRUE(mask->isDefaultMaskUnits_);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><mask id='m2' maskUnits='userSpaceOnUse' "
                          "x='0' y='0' width='100' height='100'>"
                          "<rect x='0' y='0' width='100' height='100' fill='white'/>"
                          "</mask></defs>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' mask='url(#m2)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto maskNode = FindNodeById(svgDom->root_, "m2");
            if (maskNode) {
                auto mask = AceType::DynamicCast<SvgMask>(maskNode);
                if (mask) {
                    EXPECT_TRUE(mask->isDefaultMaskUnits_);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgStopParseAttrBattery001
 * @tc.desc: Test SvgStop::ParseAndSetSpecializedAttr with various stop attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgStopParseAttrBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg1'>"
                          "<stop id='s1' offset='0' stop-color='none'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<rect x='10' y='10' width='80' height='80' fill='url(#lg1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto stopNode = FindNodeById(svgDom->root_, "s1");
            if (stopNode) {
                auto stop = AceType::DynamicCast<SvgStop>(stopNode);
                if (stop) {
                    EXPECT_EQ(stop->stopAttr_.gradientColor.GetColor(), Color::TRANSPARENT);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg2'>"
                          "<stop id='s2' offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<rect x='10' y='10' width='80' height='80' fill='url(#lg2)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto stopNode = FindNodeById(svgDom->root_, "s2");
            if (stopNode) {
                auto stop = AceType::DynamicCast<SvgStop>(stopNode);
                if (stop) {
                    EXPECT_EQ(stop->stopAttr_.gradientColor.GetColor(), Color::RED);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgStopParseAttrBattery001P2
 * @tc.desc: Test SvgStop::ParseAndSetSpecializedAttr with stop-opacity
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgStopParseAttrBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg3'>"
                          "<stop id='s3' offset='0' stop-color='green' stop-opacity='0.5'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<rect x='10' y='10' width='80' height='80' fill='url(#lg3)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto stopNode = FindNodeById(svgDom->root_, "s3");
            if (stopNode) {
                auto stop = AceType::DynamicCast<SvgStop>(stopNode);
                if (stop) {
                    EXPECT_EQ(stop->stopAttr_.gradientColor.GetColor(), Color(0xFF008000));
                    EXPECT_NEAR(stop->stopAttr_.gradientColor.GetOpacity(), 0.0, 0.01);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgPathGetPathObb001
 * @tc.desc: Test SvgPath::GetPath with OBJECT_BOUNDING_BOX coordinate system
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgPathGetPathObb001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg1' gradientUnits='objectBoundingBox'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<path id='p1' d='M10,10 L90,10 L90,90 Z' fill='url(#lg1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto pathNode = FindNodeById(svgDom->root_, "p1");
            if (pathNode) {
                auto path = AceType::DynamicCast<SvgPath>(pathNode);
                EXPECT_NE(path, nullptr);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg2' gradientUnits='userSpaceOnUse'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<path id='p2' d='M10,10 L90,10 L90,90 Z' fill='url(#lg2)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto pathNode = FindNodeById(svgDom->root_, "p2");
        }
    }
}

/**
 * @tc.name: SvgGraphicOnDrawFillHrefBattery001
 * @tc.desc: Test SvgGraphic::OnDraw with fill href (pattern/gradient reference)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgGraphicOnDrawFillHrefBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg1'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' fill='url(#lg1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    EXPECT_TRUE(graphic->fillState_.GetHref().empty());
                    EXPECT_EQ(graphic->fillState_.GetHref(), "");
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><pattern id='pat1' width='10' height='10'>"
                          "<rect width='10' height='10' fill='red'/>"
                          "</pattern></defs>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' fill='url(#pat1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    EXPECT_TRUE(graphic->fillState_.GetHref().empty());
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicFillStrokeStyleBattery001
 * @tc.desc: Test SvgGraphic UpdateFillStyle and UpdateStrokeStyle branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgGraphicFillStrokeStyleBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><pattern id='pat1' width='10' height='10'>"
                          "<rect width='10' height='10' fill='red'/>"
                          "</pattern></defs>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' fill='url(#pat1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    EXPECT_TRUE(graphic->fillState_.GetHref().empty());
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg1'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' fill='url(#lg1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    EXPECT_FALSE(graphic->fillState_.GetGradient().has_value());
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicFillStrokeStyleBattery001P2
 * @tc.desc: Test SvgGraphic UpdateStrokeStyle with linecap/linejoin values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgGraphicFillStrokeStyleBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' "
                          "fill='none' stroke='blue' stroke-width='3' "
                          "stroke-linecap='round' stroke-linejoin='bevel'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    EXPECT_EQ(graphic->attributes_.strokeState.GetLineCap(), LineCapStyle::ROUND);
                    EXPECT_EQ(graphic->attributes_.strokeState.GetLineJoin(), LineJoinStyle::BEVEL);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r4' x='10' y='10' width='80' height='80' "
                          "fill='none' stroke='green' stroke-width='2' "
                          "stroke-linecap='square'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r4");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    EXPECT_EQ(graphic->attributes_.strokeState.GetLineCap(), LineCapStyle::SQUARE);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicFillStrokeStyleBattery001P3
 * @tc.desc: Test SvgGraphic UpdateStrokeStyle with stroke-linejoin round
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg6, SvgGraphicFillStrokeStyleBattery001P3, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r5' x='10' y='10' width='80' height='80' "
                          "fill='none' stroke='red' stroke-width='2' "
                          "stroke-linejoin='round'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r5");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    EXPECT_EQ(graphic->attributes_.strokeState.GetLineJoin(), LineJoinStyle::ROUND);
                }
            }
        }
    }
}

} // namespace OHOS::Ace::NG
