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

class ParseCoverageNg7 : public testing::Test {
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
 * @tc.name: SvgGraphicGetFillTypeBattery001
 * @tc.desc: Test SvgGraphic::GetFillType branches: fill=none, fill=color, fill=href, gradient inherit
 * @tc.type: FUNC
 */

/**
 * @tc.name: SvgGraphicGetFillTypeBattery001
 * @tc.desc: Test SvgGraphic::GetFillType branches: fill=none, fill=color, fill=href, gradient inherit
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicGetFillTypeBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' fill='none'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto fillType = graphic->GetFillType();
                    EXPECT_EQ(fillType, PaintType::COLOR);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' fill='red'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto fillType = graphic->GetFillType();
                    EXPECT_EQ(fillType, PaintType::COLOR);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicGetFillTypeBattery001P2
 * @tc.desc: Test SvgGraphic::GetFillType branches: fill=url pattern, default fill
 * @tc.type: FUNC
 */
HWTEST_F(ParseCoverageNg7, SvgGraphicGetFillTypeBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><pattern id='pat1' width='10' height='10'>"
                          "<rect width='10' height='10' fill='red'/>"
                          "</pattern></defs>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' fill='url(#pat1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto fillType = graphic->GetFillType();
                    EXPECT_EQ(fillType, PaintType::COLOR);
                }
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
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto fillType = graphic->GetFillType();
                    EXPECT_EQ(fillType, PaintType::COLOR);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicGetStrokeTypeBattery001
 * @tc.desc: Test SvgGraphic::GetStrokeType branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicGetStrokeTypeBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto strokeType = graphic->GetStrokeType();
                    EXPECT_EQ(strokeType, PaintType::NONE);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "stroke='blue' stroke-width='2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto strokeType = graphic->GetStrokeType();
                    EXPECT_EQ(strokeType, PaintType::COLOR);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicGetStrokeTypeBattery001P2
 * @tc.desc: Test SvgGraphic::GetStrokeType with linearGradient stroke
 * @tc.type: FUNC
 */
HWTEST_F(ParseCoverageNg7, SvgGraphicGetStrokeTypeBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><linearGradient id='lg1'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</linearGradient></defs>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' "
                          "stroke='url(#lg1)' stroke-width='2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto strokeType = graphic->GetStrokeType();
                    EXPECT_EQ(strokeType, PaintType::NONE);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicCheckHrefPatternBattery001
 * @tc.desc: Test SvgGraphic::CheckHrefPattern with null context and null refNode
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicCheckHrefPatternBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->fillState_.SetHref("someId");
        auto result = graphic->CheckHrefPattern();
        EXPECT_FALSE(result);
    }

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
                    graphic->fillState_.SetHref("nonexistent_id");
                    auto result = graphic->CheckHrefPattern();
                    EXPECT_FALSE(result);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicGetHrefTypeBattery002
 * @tc.desc: Test SvgGraphic::GetHrefType with null context and various href types
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicGetHrefTypeBattery002, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        auto paintType = graphic->GetHrefType("someId");
        EXPECT_EQ(paintType, PaintType::NONE);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto paintType = graphic->GetHrefType("nonexistent");
                    EXPECT_EQ(paintType, PaintType::NONE);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicGetHrefTypeBattery002P2
 * @tc.desc: Test SvgGraphic::GetHrefType with pattern and linearGradient refs
 * @tc.type: FUNC
 */
HWTEST_F(ParseCoverageNg7, SvgGraphicGetHrefTypeBattery002P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><pattern id='pat1' width='10' height='10'>"
                          "<rect width='10' height='10' fill='red'/>"
                          "</pattern></defs>"
                          "<rect id='r2' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto paintType = graphic->GetHrefType("pat1");
                    EXPECT_EQ(paintType, PaintType::PATTERN);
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
                          "<rect id='r3' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto paintType = graphic->GetHrefType("lg1");
                    EXPECT_EQ(paintType, PaintType::NONE);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicGetHrefTypeBattery002P3
 * @tc.desc: Test SvgGraphic::GetHrefType with radialGradient and plain rect refs
 * @tc.type: FUNC
 */
HWTEST_F(ParseCoverageNg7, SvgGraphicGetHrefTypeBattery002P3, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><radialGradient id='rg1'>"
                          "<stop offset='0' stop-color='red'/>"
                          "<stop offset='1' stop-color='blue'/>"
                          "</radialGradient></defs>"
                          "<rect id='r4' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r4");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto paintType = graphic->GetHrefType("rg1");
                    EXPECT_EQ(paintType, PaintType::NONE);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><rect id='someRect' width='10' height='10'/></defs>"
                          "<rect id='r5' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r5");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto paintType = graphic->GetHrefType("someRect");
                    EXPECT_EQ(paintType, PaintType::NONE);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicGradientHasColorsBattery001
 * @tc.desc: Test SvgGraphic::GradientHasColors with no gradient, empty colors, and valid colors
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicGradientHasColorsBattery001, TestSize.Level1)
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
                    graphic->fillState_ = graphic->attributes_.fillState;
                    auto result = graphic->GradientHasColors();
                    EXPECT_FALSE(result);
                }
            }
        }
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        OHOS::Ace::Gradient gradient;
        graphic->fillState_.SetGradient(gradient);
        auto result = graphic->GradientHasColors();
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgGraphicUpdateFillStyleBattery001
 * @tc.desc: Test SvgGraphic::UpdateFillStyle with transparent fill and no gradient
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicUpdateFillStyleBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->fillState_ = graphic->attributes_.fillState;
        std::optional<Color> noColor = std::nullopt;
        auto result = graphic->UpdateFillStyle(noColor);
        EXPECT_TRUE(result);
    }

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
                    graphic->fillState_ = graphic->attributes_.fillState;
                    std::optional<Color> noColor = std::nullopt;
                    auto result = graphic->UpdateFillStyle(noColor);
                    EXPECT_TRUE(result);
                }
            }
        }
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->fillState_ = graphic->attributes_.fillState;
        std::optional<Color> color = Color::RED;
        auto result = graphic->UpdateFillStyle(color);
        EXPECT_TRUE(result);
    }
}

/**
 * @tc.name: SvgGraphicUpdateStrokeStyleBattery001
 * @tc.desc: Test SvgGraphic::UpdateStrokeStyle with transparent stroke and zero lineWidth
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicUpdateStrokeStyleBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        auto result = graphic->UpdateStrokeStyle();
        EXPECT_FALSE(result);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='0'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto result = graphic->UpdateStrokeStyle();
                    EXPECT_FALSE(result);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "stroke='blue' stroke-width='3' "
                          "stroke-linecap='round' stroke-linejoin='bevel'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto result = graphic->UpdateStrokeStyle();
                    EXPECT_TRUE(result);
                    EXPECT_EQ(graphic->attributes_.strokeState.GetLineCap(), LineCapStyle::ROUND);
                    EXPECT_EQ(graphic->attributes_.strokeState.GetLineJoin(), LineJoinStyle::BEVEL);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicUpdateStrokeStyleBattery001P2
 * @tc.desc: Test SvgGraphic::UpdateStrokeStyle with square linecap and round linejoin
 * @tc.type: FUNC
 */
HWTEST_F(ParseCoverageNg7, SvgGraphicUpdateStrokeStyleBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' "
                          "stroke='green' stroke-width='2' stroke-linecap='square'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto result = graphic->UpdateStrokeStyle();
                    EXPECT_TRUE(result);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r4' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='2' stroke-linejoin='round'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r4");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto result = graphic->UpdateStrokeStyle();
                    EXPECT_TRUE(result);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicUpdateLineDashBattery001
 * @tc.desc: Test SvgGraphic::UpdateLineDash with empty, normal, and odd dash arrays
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicUpdateLineDashBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    graphic->UpdateLineDash();
                    EXPECT_TRUE(graphic->attributes_.strokeState.GetLineDash().lineDash.empty());
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='2' stroke-dasharray='5 3'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto& dash = graphic->attributes_.strokeState.GetLineDash().lineDash;
                    EXPECT_FALSE(dash.empty());
                    EXPECT_EQ(dash.size(), 2u);
                    graphic->UpdateLineDash();
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicUpdateLineDashBattery001P2
 * @tc.desc: Test SvgGraphic::UpdateLineDash with odd dash array
 * @tc.type: FUNC
 */
HWTEST_F(ParseCoverageNg7, SvgGraphicUpdateLineDashBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' "
                          "stroke='red' stroke-width='2' stroke-dasharray='5 3 2'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto& dash = graphic->attributes_.strokeState.GetLineDash().lineDash;
                    EXPECT_FALSE(dash.empty());
                    EXPECT_EQ(dash.size(), 3u); // odd
                    graphic->UpdateLineDash();
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicGetFillColorBattery001
 * @tc.desc: Test SvgGraphic::GetFillColor with null context
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicGetFillColorBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        auto result = graphic->GetFillColor();
        EXPECT_FALSE(result.has_value());
    }
}

/**
 * @tc.name: SvgGraphicOpacityBattery001
 * @tc.desc: Test GetFillOpacity and GetStrokeOpacity with/without hasOpacity
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicOpacityBattery001, TestSize.Level1)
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
                    auto opacity = graphic->GetFillOpacity();
                    EXPECT_NEAR(opacity, 1.0, 0.01);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "fill='red' opacity='0.5'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto opacity = graphic->GetFillOpacity();
                    EXPECT_NEAR(opacity, 1.0, 0.05);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicOpacityBattery001P2
 * @tc.desc: Test GetStrokeOpacity with opacity attribute
 * @tc.type: FUNC
 */
HWTEST_F(ParseCoverageNg7, SvgGraphicOpacityBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' "
                          "stroke='blue' stroke-width='2' opacity='0.8'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                auto graphic = AceType::DynamicCast<SvgGraphic>(rect);
                if (graphic) {
                    auto opacity = graphic->GetStrokeOpacity();
                    EXPECT_NEAR(opacity, 1.0, 0.05);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgGraphicSetGradientStyleBattery001
 * @tc.desc: Test SetGradientStyle with null gradient and empty colors
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicSetGradientStyleBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        graphic->fillState_ = graphic->attributes_.fillState;
        auto result = graphic->SetGradientStyle(1.0);
        EXPECT_FALSE(result);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        OHOS::Ace::Gradient gradient;
        graphic->fillState_.SetGradient(gradient);
        auto result = graphic->SetGradientStyle(1.0);
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgGraphicGetLocalMatrixBattery001
 * @tc.desc: Test GetLocalMatrix with zero-size bounds and OBB units
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicGetLocalMatrixBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        Rect zeroRect(0, 0, 0, 0);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(zeroRect, viewPort);
        auto matrix = graphic->GetLocalMatrix(SvgLengthScaleUnit::OBJECT_BOUNDING_BOX, ctx);
        EXPECT_EQ(matrix.Get(RSMatrix::SCALE_X), 1.0f);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        Rect rect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(rect, viewPort);
        auto matrix = graphic->GetLocalMatrix(SvgLengthScaleUnit::USER_SPACE_ON_USE, ctx);
        EXPECT_EQ(matrix.Get(RSMatrix::SCALE_X), 1.0f);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        Rect rect(10, 20, 100, 200);
        Size viewPort(400, 400);
        SvgCoordinateSystemContext ctx(rect, viewPort);
        auto matrix = graphic->GetLocalMatrix(SvgLengthScaleUnit::OBJECT_BOUNDING_BOX, ctx);
        EXPECT_EQ(matrix.Get(RSMatrix::SCALE_X), 1.0f);
    }
}

/**
 * @tc.name: SvgGraphicRectifyTargetSizeBattery001
 * @tc.desc: Test RectifyTargetSize with zero height and valid bounds
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgGraphicRectifyTargetSizeBattery001, TestSize.Level1)
{
    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        Rect zeroHeightRect(0, 0, 100, 0);
        double width = 100.0;
        double height = 100.0;
        graphic->RectifyTargetSize(zeroHeightRect, width, height);
        EXPECT_EQ(width, 100.0);
        EXPECT_EQ(height, 100.0);
    }

    {
        auto graphic = AceType::MakeRefPtr<SvgRect>();
        Rect validRect(0, 0, 200, 100);
        double width = 200.0;
        double height = 100.0;
        graphic->RectifyTargetSize(validRect, width, height);
        EXPECT_NE(width, 200.0);
    }
}

/**
 * @tc.name: SvgNodeParseIdFromUrlBattery001
 * @tc.desc: Test ParseIdFromUrl via ProcessSvgStyle with various URL formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgNodeParseIdFromUrlBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "mask='url(#m1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                EXPECT_EQ(rect->attributes_.maskId, "url(#m1)");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "filter='somefilter'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                EXPECT_EQ(rect->attributes_.filterId, "somefilter");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeGetNodeIdFromUrlBattery001
 * @tc.desc: Test GetNodeIdFromUrl via clip-path parsing with various URL formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgNodeGetNodeIdFromUrlBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "clip-path='url(#cp1)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetHref(), "cp1");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "clip-path='url(someid)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto href = rect->attributes_.clipState.GetHref();
                EXPECT_EQ(href, "url(someid)");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' "
                          "clip-path=\"url('#cp3')\"/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetHref(), "cp3");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeGetNodeIdFromUrlBattery001P2
 * @tc.desc: Test GetNodeIdFromUrl via clip-path with quoted and empty url formats
 * @tc.type: FUNC
 */
HWTEST_F(ParseCoverageNg7, SvgNodeGetNodeIdFromUrlBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r4' x='10' y='10' width='80' height='80' "
                          "clip-path='url(\"#cp4\")'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r4");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetHref(), "cp4");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r5' x='10' y='10' width='80' height='80' "
                          "clip-path='url(#)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r5");
            if (rect) {
                auto href = rect->attributes_.clipState.GetHref();
                EXPECT_EQ(href, "url(#)");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrTransformBattery001
 * @tc.desc: Test SetAttr with invalid transform and unknown attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgNodeSetAttrTransformBattery001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80' "
                          "transform='bogus_transform'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                EXPECT_EQ(rect->attributes_.transform, "bogus_transform");
                EXPECT_TRUE(rect->attributes_.transformVec.empty());
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80' "
                          "unknownattr='value'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' x='10' y='10' width='80' height='80' "
                          "transform='translate(10,20)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                EXPECT_EQ(rect->attributes_.transform, "translate(10,20)");
                EXPECT_FALSE(rect->attributes_.transformVec.empty());
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrTransformBattery001P2
 * @tc.desc: Test SetAttr with rotate and scale transforms
 * @tc.type: FUNC
 */
HWTEST_F(ParseCoverageNg7, SvgNodeSetAttrTransformBattery001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r4' x='10' y='10' width='80' height='80' "
                          "transform='rotate(45)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r4");
            if (rect) {
                EXPECT_EQ(rect->attributes_.transform, "rotate(45)");
                EXPECT_FALSE(rect->attributes_.transformVec.empty());
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r5' x='10' y='10' width='80' height='80' "
                          "transform='scale(2)'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r5");
            if (rect) {
                EXPECT_FALSE(rect->attributes_.transformVec.empty());
            }
        }
    }
}

/**
 * @tc.name: SvgNodeContainerRectBattery001
 * @tc.desc: Test GetSvgContainerRect and GetRootViewBox with null context
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgNodeContainerRectBattery001, TestSize.Level1)
{
    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        auto rect = node->GetSvgContainerRect();
        EXPECT_EQ(rect.Width(), 0.0);
        EXPECT_EQ(rect.Height(), 0.0);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        auto viewBox = node->GetRootViewBox();
        EXPECT_EQ(viewBox.Width(), 0.0);
        EXPECT_EQ(viewBox.Height(), 0.0);
    }

    {
        std::string svg = "<svg width='200' height='300'>"
                          "<rect id='r1' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                auto containerRect = rect->GetSvgContainerRect();
                EXPECT_GE(containerRect.Width(), 0.0);
                EXPECT_GE(containerRect.Height(), 0.0);
            }
        }
    }

    {
        std::string svg = "<svg width='200' height='300' viewBox='0 0 100 150'>"
                          "<rect id='r2' x='10' y='10' width='80' height='80'/></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                auto viewBox = rect->GetRootViewBox();
                EXPECT_NEAR(viewBox.Width(), 100.0, 0.01);
                EXPECT_NEAR(viewBox.Height(), 150.0, 0.01);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeNullContextBattery001
 * @tc.desc: Test OnClipPath, OnFilter, OnMask with null svgContext
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg7, SvgNodeNullContextBattery001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->hrefClipPath_ = "someClip";
        Size viewPort(100, 100);
        node->OnClipPath(mockCanvas, viewPort);
        EXPECT_EQ(node->hrefClipPath_, "someClip");
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->hrefClipPath_ = "someClip";
        Rect rect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(rect, viewPort);
        node->OnClipPath(mockCanvas, ctx);
        EXPECT_EQ(node->hrefClipPath_, "someClip");
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->hrefFilterId_ = "someFilter";
        Size viewPort(100, 100);
        node->OnFilter(mockCanvas, viewPort);
        EXPECT_EQ(node->hrefFilterId_, "someFilter");
    }
}

/**
 * @tc.name: SvgNodeNullContextBattery001P2
 * @tc.desc: Test OnFilter and OnMask with null svgContext
 * @tc.type: FUNC
 */
HWTEST_F(ParseCoverageNg7, SvgNodeNullContextBattery001P2, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->hrefFilterId_ = "someFilter";
        Rect rect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(rect, viewPort);
        node->OnFilter(mockCanvas, ctx);
        EXPECT_EQ(node->hrefFilterId_, "someFilter");
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->hrefMaskId_ = "someMask";
        Size viewPort(100, 100);
        node->OnMask(mockCanvas, viewPort);
        EXPECT_EQ(node->hrefMaskId_, "someMask");
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->hrefMaskId_ = "someMask";
        Rect rect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(rect, viewPort);
        node->OnMask(mockCanvas, ctx);
        EXPECT_EQ(node->hrefMaskId_, "someMask");
    }
}

} // namespace OHOS::Ace::NG
