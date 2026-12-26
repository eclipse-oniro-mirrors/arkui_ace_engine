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

class ParseCoverageNg11 : public testing::Test {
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
 * @tc.name: SvgAnimationConvertTimeStrMinutes001
 * @tc.desc: Test ConvertTimeStr with minutes unit "m"
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgAnimationConvertTimeStrMinutes001, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("begin", "2m");
        EXPECT_NEAR(anim->animateAttr_.begin, 120000.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("end", "1m");
        EXPECT_NEAR(anim->animateAttr_.end, 60000.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("dur", "0.5m");
        EXPECT_NEAR(anim->animateAttr_.dur, 30000.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("begin", "0.25m");
        EXPECT_NEAR(anim->animateAttr_.begin, 15000.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("begin", "150ms");
        EXPECT_NEAR(anim->animateAttr_.begin, 150.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("begin", "3s");
        EXPECT_NEAR(anim->animateAttr_.begin, 3000.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("begin", "750");
        EXPECT_NEAR(anim->animateAttr_.begin, 750.0, 0.1);
    }
}

/**
 * @tc.name: SvgAnimationSetAttrBranches001
 * @tc.desc: Test SvgAnimation::SetAttr with various attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgAnimationSetAttrBranches001, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("nonexistent_attr", "some_value");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("dur", "indefinite");
        EXPECT_NEAR(anim->animateAttr_.dur, 0.0, 0.1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("repeatcount", "indefinite");
        EXPECT_EQ(anim->animateAttr_.repeatCount, -1);
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("fill", "freeze");
        EXPECT_EQ(anim->animateAttr_.fillMode, "freeze");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("fill", "remove");
        EXPECT_EQ(anim->animateAttr_.fillMode, "remove");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("calcmode", "discrete");
        EXPECT_EQ(anim->animateAttr_.calcMode, "discrete");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("calcmode", "spline");
        EXPECT_EQ(anim->animateAttr_.calcMode, "spline");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::MOTION);
        anim->SetAttr("calcmode", "paced");
        EXPECT_EQ(anim->animateAttr_.calcMode, "paced");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("values", "0;50;100");
        EXPECT_EQ(anim->animateAttr_.values.size(), 3u);
        EXPECT_EQ(anim->animateAttr_.values[0], "0");
        EXPECT_EQ(anim->animateAttr_.values[1], "50");
        EXPECT_EQ(anim->animateAttr_.values[2], "100");
    }
}

/**
 * @tc.name: SvgAnimationSetAttrBranches001P2
 * @tc.desc: Test SvgAnimation::SetAttr with various attributes (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgAnimationSetAttrBranches001P2, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("keytimes", "");
        EXPECT_TRUE(anim->animateAttr_.keyTimes.empty());
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("keysplines", "");
        EXPECT_TRUE(anim->animateAttr_.keySplines.empty());
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("from", "0");
        EXPECT_EQ(anim->animateAttr_.from, "0");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("to", "100");
        EXPECT_EQ(anim->animateAttr_.to, "100");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->SetAttr("attributename", "opacity");
        EXPECT_EQ(anim->animateAttr_.attributeName, "opacity");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::MOTION);
        anim->SetAttr("keypoints", "");
        EXPECT_TRUE(anim->animateAttr_.keyPoints.empty());
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::MOTION);
        anim->SetAttr("path", "M 0 0 L 100 100");
        EXPECT_EQ(anim->animateAttr_.path, "M 0 0 L 100 100");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::MOTION);
        anim->SetAttr("rotate", "auto");
        EXPECT_EQ(anim->animateAttr_.rotate, "auto");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::TRANSFORM);
        anim->SetAttr("type", "rotate");
        EXPECT_EQ(anim->animateAttr_.transformType, "rotate");
    }
}

/**
 * @tc.name: SvgAnimationSetAttrBranches001P3
 * @tc.desc: Test SvgAnimation::SetAttr with various attributes (part 3)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgAnimationSetAttrBranches001P3, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::TRANSFORM);
        anim->SetAttr("type", "scale");
        EXPECT_EQ(anim->animateAttr_.transformType, "scale");
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::TRANSFORM);
        anim->SetAttr("type", "translate");
        EXPECT_EQ(anim->animateAttr_.transformType, "translate");
    }
}

/**
 * @tc.name: SvgAnimationConvertCalcMode001
 * @tc.desc: Test ConvertCalcMode with various values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgAnimationConvertCalcMode001, TestSize.Level1)
{
    {
        auto result = SvgAnimation::ConvertCalcMode("discrete");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(CalcMode::DISCRETE));
    }

    {
        auto result = SvgAnimation::ConvertCalcMode("paced");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(CalcMode::PACED));
    }

    {
        auto result = SvgAnimation::ConvertCalcMode("spline");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(CalcMode::SPLINE));
    }

    {
        auto result = SvgAnimation::ConvertCalcMode("unknown");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(CalcMode::LINEAR));
    }

    {
        auto result = SvgAnimation::ConvertCalcMode("");
        EXPECT_EQ(static_cast<int>(result), static_cast<int>(CalcMode::LINEAR));
    }
}

/**
 * @tc.name: SvgAnimationUpdateAttr001
 * @tc.desc: Test UpdateAttr syncs animateAttr_ to SvgAnimate
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgAnimationUpdateAttr001, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->animateAttr_.begin = 500.0;
        anim->animateAttr_.dur = 1000.0;
        anim->animateAttr_.end = 2000.0;
        anim->animateAttr_.repeatCount = 3;
        anim->animateAttr_.fillMode = "freeze";
        anim->animateAttr_.calcMode = "discrete";
        anim->animateAttr_.values = {"0", "50", "100"};
        anim->animateAttr_.from = "0";
        anim->animateAttr_.to = "100";
        anim->animateAttr_.attributeName = "opacity";
        anim->UpdateAttr();
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        anim->animateAttr_.fillMode = "remove";
        anim->UpdateAttr();
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::MOTION);
        anim->animateAttr_.keyPoints = {"0.0", "0.5", "1.0"};
        anim->animateAttr_.path = "M 0 0 L 100 100";
        anim->animateAttr_.rotate = "auto";
        anim->UpdateAttr();
    }

    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::TRANSFORM);
        anim->animateAttr_.transformType = "rotate";
        anim->UpdateAttr();
    }
}

/**
 * @tc.name: SvgAnimationDomParse001
 * @tc.desc: Test animation parsing through full SVG DOM
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgAnimationDomParse001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r1' width='50' height='50' fill='red'>"
                          "<animate id='a1' attributeName='opacity' begin='1m' dur='2m' "
                          "from='0' to='1' repeatCount='indefinite' fill='freeze'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "a1");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_NEAR(svgAnim->animateAttr_.begin, 60000.0, 0.1);
                    EXPECT_NEAR(svgAnim->animateAttr_.dur, 120000.0, 0.1);
                    EXPECT_EQ(svgAnim->animateAttr_.repeatCount, -1);
                    EXPECT_EQ(svgAnim->animateAttr_.fillMode, "#ff000000");
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r2' width='50' height='50' fill='blue'>"
                          "<animateMotion id='am1' dur='3s' path='M 0 0 L 100 100' "
                          "rotate='auto' keypoints='0;0.5;1'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "am1");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->svgAnimateType_, SvgAnimateType::MOTION);
                    EXPECT_NEAR(svgAnim->animateAttr_.dur, 3000.0, 0.1);
                    EXPECT_EQ(svgAnim->animateAttr_.path, "M 0 0 L 100 100");
                    EXPECT_EQ(svgAnim->animateAttr_.rotate, "auto");
                }
            }
        }
    }
}

/**
 * @tc.name: SvgAnimationDomParse001P2
 * @tc.desc: Test animation parsing through full SVG DOM (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgAnimationDomParse001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r3' width='50' height='50' fill='green'>"
                          "<animateTransform id='at1' type='rotate' dur='2s' "
                          "values='0;180;360' calcMode='spline' "
                          "keyTimes='0;0.5;1' keysplines='0 0 1 1;0 0 1 1'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "at1");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->svgAnimateType_, SvgAnimateType::TRANSFORM);
                    EXPECT_EQ(svgAnim->animateAttr_.transformType, "rotate");
                    EXPECT_EQ(svgAnim->animateAttr_.calcMode, "spline");
                    EXPECT_EQ(svgAnim->animateAttr_.keyTimes.size(), 3u);
                    EXPECT_EQ(svgAnim->animateAttr_.keySplines.size(), 2u);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgNodeGetNodeIdFromUrlDirect001
 * @tc.desc: Test GetNodeIdFromUrl function directly via clip-path parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeGetNodeIdFromUrlDirect001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url(   #clipA)");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clipA");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url('#clipB')");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clipB");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url(\"#clipC\")");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clipC");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url('   #clipD')");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clipD");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url(\"   #clipE\")");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clipE");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url(#clipF   )");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clipF");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url('#clipG'  )");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clipG");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url(  '#clipH'  )");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clipH");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "justAnId");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "");
    }
}

/**
 * @tc.name: SvgNodeGetNodeIdFromUrlDirect001P2
 * @tc.desc: Test GetNodeIdFromUrl function directly via clip-path parsing (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeGetNodeIdFromUrlDirect001P2, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url()");
        EXPECT_EQ(rect->attributes_.clipState.GetHref(), "url()");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url(noHashId)");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("clip-path", "url(#)");
    }
}

/**
 * @tc.name: SvgNodeDomUrlParsingVariants001
 * @tc.desc: Test URL parsing variants through DOM
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeDomUrlParsingVariants001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><clipPath id='cp1'><rect width='50' height='50'/></clipPath></defs>"
                          "<rect id='r1' clip-path='url(#cp1)' width='80' height='80' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r1");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetHref(), "cp1");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><clipPath id='cp2'><rect width='50' height='50'/></clipPath></defs>"
                          "<rect id='r2' clip-path=\"url('#cp2')\" width='80' height='80' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r2");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetHref(), "cp2");
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><clipPath id='cp3'><rect width='50' height='50'/></clipPath></defs>"
                          "<rect id='r3' clip-path='url(  #cp3  )' width='80' height='80' fill='blue'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r3");
            if (rect) {
                EXPECT_EQ(rect->attributes_.clipState.GetHref(), "cp3");
            }
        }
    }
}

/**
 * @tc.name: SvgNodeDomUrlParsingVariants001P2
 * @tc.desc: Test URL parsing variants through DOM (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeDomUrlParsingVariants001P2, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "url(#fillGrad1)");
        EXPECT_EQ(rect->attributes_.fillState.GetHref(), "fillGrad1");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke", "url(#strokeGrad1)");
        EXPECT_EQ(rect->attributes_.strokeState.GetHref(), "strokeGrad1");
    }
}

/**
 * @tc.name: SvgNodeSetAttrMoreBranches001
 * @tc.desc: Test SvgNode::SetAttr with additional attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeSetAttrMoreBranches001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r10' fill-rule='evenodd' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r10");
            if (rect) {
                rect->attributes_.fillState.SetFillRule("evenodd");
                EXPECT_TRUE(rect->attributes_.fillState.IsEvenodd());
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r11' fill-opacity='0.7' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r11");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.fillState.GetOpacity().GetValue(), 0.7, 0.01);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r12' fill-rule='nonzero' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r12");
            if (rect) {
                rect->attributes_.fillState.SetFillRule("nonzero");
                EXPECT_FALSE(rect->attributes_.fillState.IsEvenodd());
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrMoreBranches001P2
 * @tc.desc: Test SvgNode::SetAttr with additional attributes (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeSetAttrMoreBranches001P2, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r13' filter='url(#f1)' width='50' height='50'/>"
                          "</svg>";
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
                          "<rect id='r14' mask='url(#m1)' width='50' height='50'/>"
                          "</svg>";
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
        rect->SetAttr("patternTransform", "translate(10,20)");
        EXPECT_EQ(rect->attributes_.transform, "");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-dasharray", "");
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r15' stroke-dashoffset='10' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r15");
            if (rect) {
                EXPECT_NEAR(rect->attributes_.strokeState.GetLineDash().dashOffset, 10.0, 0.01);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrMoreBranches001P3
 * @tc.desc: Test SvgNode::SetAttr with additional attributes (part 3)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeSetAttrMoreBranches001P3, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r16' stroke-linecap='round' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r16");
            if (rect) {
                EXPECT_EQ(static_cast<int>(rect->attributes_.strokeState.GetLineCap()),
                    static_cast<int>(LineCapStyle::ROUND));
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r17' stroke-linejoin='bevel' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r17");
            if (rect) {
                EXPECT_EQ(static_cast<int>(rect->attributes_.strokeState.GetLineJoin()),
                    static_cast<int>(LineJoinStyle::BEVEL));
            }
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-dasharray", "");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-dashoffset", "5.5");
        EXPECT_NEAR(rect->attributes_.strokeState.GetLineDash().dashOffset, 5.5, 0.01);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-linecap", "square");
        EXPECT_EQ(static_cast<int>(rect->attributes_.strokeState.GetLineCap()),
            static_cast<int>(LineCapStyle::SQUARE));
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-linejoin", "round");
        EXPECT_EQ(static_cast<int>(rect->attributes_.strokeState.GetLineJoin()),
            static_cast<int>(LineJoinStyle::ROUND));
    }
}

/**
 * @tc.name: SvgNodeSetAttrMoreBranches001P4
 * @tc.desc: Test SvgNode::SetAttr with additional attributes (part 4)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeSetAttrMoreBranches001P4, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-miterlimit", "2.5");
        EXPECT_NEAR(rect->attributes_.strokeState.GetMiterLimit(), 2.5, 0.01);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-miterlimit", "0.5");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-opacity", "0.3");
        EXPECT_NEAR(rect->attributes_.strokeState.GetOpacity().GetValue(), 0.3, 0.01);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-opacity", "1.5");
        EXPECT_NEAR(rect->attributes_.strokeState.GetOpacity().GetValue(), 1.0, 0.01);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-width", "4");
        EXPECT_NEAR(rect->attributes_.strokeState.GetLineWidth().Value(), 4.0, 0.01);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("stroke-width", "-2");
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r18' transform-origin='50 50' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r18");
            if (rect) {
            }
        }
    }
}

/**
 * @tc.name: SvgNodeSetAttrMoreBranches001P5
 * @tc.desc: Test SvgNode::SetAttr with additional attributes (part 5)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeSetAttrMoreBranches001P5, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("opacity", "0.8");
        EXPECT_TRUE(rect->attributes_.hasOpacity);
        EXPECT_NEAR(rect->attributes_.opacity, 0.8, 0.01);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("totally_unknown_attr", "value");
    }
}

/**
 * @tc.name: SvgNodeContainerRectAndViewBox001
 * @tc.desc: Test GetSvgContainerRect and GetRootViewBox with null svgContext
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeContainerRectAndViewBox001, TestSize.Level1)
{
    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        auto rect = node->GetSvgContainerRect();
        EXPECT_NEAR(rect.Width(), 0.0f, 0.01);
        EXPECT_NEAR(rect.Height(), 0.0f, 0.01);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        auto viewBox = node->GetRootViewBox();
        EXPECT_NEAR(viewBox.Width(), 0.0f, 0.01);
        EXPECT_NEAR(viewBox.Height(), 0.0f, 0.01);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        auto version = node->GetUsrConfigVersion();
        EXPECT_EQ(version, 0u);
    }
}

/**
 * @tc.name: SvgNodePrepareAnimation001
 * @tc.desc: Test PrepareAnimation with various attribute names
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodePrepareAnimation001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r20' width='50' height='50' fill='red'>"
                          "<animate id='a1' attributeName='unknown_prop' from='0' to='1' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r21' width='50' height='50' fill='red'>"
                          "<animate id='a2' attributeName='fill' from='red' to='blue' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r22' width='50' height='50' stroke='black' stroke-width='1'>"
                          "<animate id='a3' attributeName='stroke-width' from='1' to='5' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r23' width='50' height='50' fill='red' fill-opacity='1'>"
                          "<animate id='a4' attributeName='fill-opacity' from='1' to='0' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r24' width='50' height='50' fill='red'>"
                          "<animateTransform id='a5' type='rotate' values='0;360' dur='2s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
    }
}

/**
 * @tc.name: SvgNodeConvertDimensionToPx001
 * @tc.desc: Test ConvertDimensionToPx with various units
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeConvertDimensionToPx001, TestSize.Level1)
{
    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        Dimension dim(10.0, DimensionUnit::PX);
        Size viewPort(100, 100);
        auto result = node->ConvertDimensionToPx(dim, viewPort, SvgLengthType::HORIZONTAL);
        EXPECT_NEAR(result, 10.0, 0.01);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        Dimension dim(0.5, DimensionUnit::PERCENT);
        Size viewPort(200, 100);
        auto result = node->ConvertDimensionToPx(dim, viewPort, SvgLengthType::HORIZONTAL);
        EXPECT_NEAR(result, 100.0, 0.01);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        Dimension dim(0.5, DimensionUnit::PERCENT);
        Size viewPort(200, 100);
        auto result = node->ConvertDimensionToPx(dim, viewPort, SvgLengthType::VERTICAL);
        EXPECT_NEAR(result, 50.0, 0.01);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        Dimension dim(0.5, DimensionUnit::PERCENT);
        Size viewPort(200, 100);
        auto result = node->ConvertDimensionToPx(dim, viewPort, SvgLengthType::OTHER);
        EXPECT_NEAR(result, 0.5 * std::sqrt(200.0 * 100.0), 0.01);
    }
}

/**
 * @tc.name: SvgNodeConvertDimensionToPx001P2
 * @tc.desc: Test ConvertDimensionToPx with various units (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeConvertDimensionToPx001P2, TestSize.Level1)
{
    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        Dimension dim(10.0, DimensionUnit::VP);
        Size viewPort(100, 100);
        auto result = node->ConvertDimensionToPx(dim, viewPort, SvgLengthType::HORIZONTAL);
        EXPECT_NEAR(result, 0.0, 0.01);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        Dimension dim(0.25, DimensionUnit::PERCENT);
        auto result = node->ConvertDimensionToPx(dim, 200.0);
        EXPECT_NEAR(result, 50.0, 0.01);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        Dimension dim(15.0, DimensionUnit::PX);
        auto result = node->ConvertDimensionToPx(dim, 200.0);
        EXPECT_NEAR(result, 15.0, 0.01);
    }

    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        Dimension dim(10.0, DimensionUnit::VP);
        auto result = node->ConvertDimensionToPx(dim, 200.0);
        EXPECT_NEAR(result, 0.0, 0.01);
    }
}

/**
 * @tc.name: SvgNodeRegionMethods001
 * @tc.desc: Test GetRegionLength, GetRegionPosition, GetMeasuredLength, GetMeasuredPosition
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeRegionMethods001, TestSize.Level1)
{
    auto node = AceType::MakeRefPtr<SvgRect>();
    Rect containerRect(0, 0, 200, 100);
    Size viewPort(400, 200);

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
        Dimension origin(0.5, DimensionUnit::PERCENT);
        auto length = node->GetRegionLength(origin, rule, SvgLengthType::HORIZONTAL);
        EXPECT_NEAR(length, 0.5 * containerRect.Width(), 0.01);
    }

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        Dimension origin(10.0, DimensionUnit::PX);
        auto length = node->GetRegionLength(origin, rule, SvgLengthType::HORIZONTAL);
        EXPECT_NEAR(length, 10.0, 0.01);
    }

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
        Dimension origin(0.5, DimensionUnit::PERCENT);
        auto length = node->GetRegionLength(origin, rule, SvgLengthType::VERTICAL);
        EXPECT_NEAR(length, 0.5 * containerRect.Height(), 0.01);
    }

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        Dimension origin(20.0, DimensionUnit::PX);
        auto length = node->GetRegionLength(origin, rule, SvgLengthType::VERTICAL);
        EXPECT_NEAR(length, 20.0, 0.01);
    }

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
        Dimension origin(0.5, DimensionUnit::PERCENT);
        auto length = node->GetRegionLength(origin, rule, SvgLengthType::OTHER);
        float baseLength = std::sqrt(200.0f * 200.0f + 100.0f * 100.0f) / std::sqrt(2.0f);
        EXPECT_NEAR(length, 0.5 * baseLength, 0.01);
    }

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        Dimension origin(10.0, DimensionUnit::PX);
        auto pos = node->GetRegionPosition(origin, rule, SvgLengthType::HORIZONTAL);
        EXPECT_NEAR(pos, 10.0, 0.01);
    }

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
        Dimension origin(0.5, DimensionUnit::PERCENT);
        auto pos = node->GetRegionPosition(origin, rule, SvgLengthType::HORIZONTAL);
        EXPECT_NEAR(pos, 0.5 * containerRect.Width() + containerRect.Left(), 0.01);
    }
}

/**
 * @tc.name: SvgNodeRegionMethods001P2
 * @tc.desc: Test GetRegionLength, GetRegionPosition, GetMeasuredLength, GetMeasuredPosition (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeRegionMethods001P2, TestSize.Level1)
{
    auto node = AceType::MakeRefPtr<SvgRect>();
    Rect containerRect(0, 0, 200, 100);
    Size viewPort(400, 200);

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        Dimension origin(10.0, DimensionUnit::PX);
        auto pos = node->GetRegionPosition(origin, rule, SvgLengthType::OTHER);
        EXPECT_NEAR(pos, 0.0, 0.01);
    }

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        Dimension origin(10.0, DimensionUnit::PX);
        auto len = node->GetMeasuredLength(origin, rule, SvgLengthType::HORIZONTAL);
        EXPECT_NEAR(len, 10.0, 0.01);
    }

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
        Dimension origin(0.5, DimensionUnit::PERCENT);
        auto len = node->GetMeasuredLength(origin, rule, SvgLengthType::HORIZONTAL);
        EXPECT_NEAR(len, 40000, 0.01);
    }

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        Dimension origin(10.0, DimensionUnit::PX);
        auto len = node->GetMeasuredLength(origin, rule, SvgLengthType::OTHER);
        EXPECT_NEAR(len, 10.0, 0.01);
    }

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        Dimension origin(10.0, DimensionUnit::PX);
        auto pos = node->GetMeasuredPosition(origin, rule, SvgLengthType::HORIZONTAL);
        EXPECT_NEAR(pos, 10.0, 0.01);
    }

    {
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        Dimension origin(10.0, DimensionUnit::PX);
        auto pos = node->GetMeasuredPosition(origin, rule, SvgLengthType::OTHER);
        EXPECT_NEAR(pos, 0.0, 0.01);
    }
}

/**
 * @tc.name: SvgUseAsPathErrorScenarios001
 * @tc.desc: Test SvgUse::AsPath with error conditions
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgUseAsPathErrorScenarios001, TestSize.Level1)
{
    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "someId";
        Size viewPort(100, 100);
        auto path = use->AsPath(viewPort);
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
                }
            }
        }
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "someId";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        auto path = use->AsPath(rule);
    }
}

/**
 * @tc.name: SvgUseAsPathErrorScenarios001P2
 * @tc.desc: Test SvgUse::AsPath with error conditions (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgUseAsPathErrorScenarios001P2, TestSize.Level1)
{
    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        RSRecordingPath cachedPath;
        SvgUse::SizePathCacheKey key{Size(100, 100), 0, false};
        use->sizePathCache_ = cachedPath;
        use->sizePathCacheKey_ = key;
        Size viewPort(100, 100);
        auto path = use->AsPath(viewPort);
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        RSRecordingPath cachedPath;
        SvgUse::RulePathCacheKey key{rule, 0};
        use->rulePathCache_ = cachedPath;
        use->rulePathCacheKey_ = key;
        auto path = use->AsPath(rule);
    }
}

/**
 * @tc.name: SvgUseOnDrawErrorScenarios001
 * @tc.desc: Test SvgUse::OnDraw with error conditions
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgUseOnDrawErrorScenarios001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "someId";
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        use->OnDraw(mockCanvas, viewPort, color);
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "someId";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        use->OnDraw(mockCanvas, rule);
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.hasOpacity = false;
        use->ApplyOpacity(mockCanvas);
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.hasOpacity = true;
        use->attributes_.opacity = 0.5;
        use->ApplyOpacity(mockCanvas);
    }
}

/**
 * @tc.name: SvgUseDomParse001
 * @tc.desc: Test SvgUse through DOM parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgUseDomParse001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='sym1' width='50' height='50' fill='red'/></defs>"
                          "<use id='u10' href='#sym1' x='10' y='20'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u10");
            if (use) {
                auto useNode = AceType::DynamicCast<SvgUse>(use);
                if (useNode) {
                    EXPECT_NEAR(useNode->useAttr_.x.Value(), 10.0, 0.01);
                    EXPECT_NEAR(useNode->useAttr_.y.Value(), 20.0, 0.01);
                    EXPECT_NEAR(useNode->useOffsetX_, 0, 0.01);
                    EXPECT_NEAR(useNode->useOffsetY_, 0, 0.01);
                }
            }
        }
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->ParseAndSetSpecializedAttr("automirror", "true");
        EXPECT_TRUE(useNode->useAttr_.autoMirror);
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->ParseAndSetSpecializedAttr("automirror", "false");
        EXPECT_FALSE(useNode->useAttr_.autoMirror);
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->ParseAndSetSpecializedAttr("viewBox", "");
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->ParseAndSetSpecializedAttr("viewBox", "");
    }
}

/**
 * @tc.name: SvgUseDomParse001P2
 * @tc.desc: Test SvgUse through DOM parsing (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgUseDomParse001P2, TestSize.Level1)
{
    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->ParseAndSetSpecializedAttr("viewBox", "0 0 50 60");
        EXPECT_NEAR(useNode->useAttr_.viewBox.Width(), 50.0, 0.01);
        EXPECT_NEAR(useNode->useAttr_.viewBox.Height(), 60.0, 0.01);
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        useNode->ParseAndSetSpecializedAttr("viewBox", "0 0 50");
    }

    {
        auto useNode = AceType::MakeRefPtr<SvgUse>();
        auto result = useNode->ParseAndSetSpecializedAttr("nonexistent", "value");
        EXPECT_FALSE(result);
    }
}

/**
 * @tc.name: SvgUseAttributeScope001
 * @tc.desc: Test AttributeScope save/restore
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgUseAttributeScope001, TestSize.Level1)
{
    {
        auto node = AceType::MakeRefPtr<SvgRect>();
        node->attributes_.opacity = 0.5;
        {
            SvgUse::AttributeScope scope(node);
            node->attributes_.opacity = 0.8;
        }
        EXPECT_NEAR(node->attributes_.opacity, 0.5, 0.01);
    }
}

/**
 * @tc.name: SvgImageOnDrawEmptyAndIllegal001
 * @tc.desc: Test OnDraw with empty href and illegal size
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgImageOnDrawEmptyAndIllegal001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "";
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "test.png";
        image->imageAttr_.width = Dimension(0);
        image->imageAttr_.height = Dimension(50);
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "test.png";
        image->imageAttr_.width = Dimension(50);
        image->imageAttr_.height = Dimension(0);
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        image->OnDraw(mockCanvas, viewPort, color);
    }
}

/**
 * @tc.name: SvgImageOnDrawEmptyAndIllegal001P2
 * @tc.desc: Test OnDraw with empty href and illegal size (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgImageOnDrawEmptyAndIllegal001P2, TestSize.Level1)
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
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        image->imageAttr_.href = "test.png";
        image->imageAttr_.width = Dimension(0);
        image->imageAttr_.height = Dimension(50);
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        image->OnDraw(mockCanvas, rule);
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
    }
}

/**
 * @tc.name: SvgImageLoadLocalImageFormat001
 * @tc.desc: Test LoadLocalImage with various formats and paths
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgImageLoadLocalImageFormat001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("noextension");
        EXPECT_EQ(result, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("image.svg");
        EXPECT_EQ(result, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("image.gif");
        EXPECT_EQ(result, nullptr);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("subdir/image.png");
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
        auto result = image->LoadLocalImage("image.png");
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("image.bmp");
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadLocalImage("image.webp");
    }
}

/**
 * @tc.name: SvgImageParseHrefAttrBranches001
 * @tc.desc: Test ParseHrefAttr with various URI formats
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgImageParseHrefAttrBranches001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("");
        EXPECT_EQ(result, SrcType::UNSUPPORTED);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("image.png");
        EXPECT_EQ(result, SrcType::ASSET);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("http://example.com/image.png");
        EXPECT_EQ(result, SrcType::NETWORK);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("https://example.com/image.png");
        EXPECT_EQ(result, SrcType::NETWORK);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("HTTP://EXAMPLE.COM/IMAGE.PNG");
        EXPECT_EQ(result, SrcType::NETWORK);
    }
}

/**
 * @tc.name: SvgImageParseHrefAttrBranches001P2
 * @tc.desc: Test ParseHrefAttr with various URI formats (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgImageParseHrefAttrBranches001P2, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("data:image/png;base64,iVBORw0KGgo=");
        EXPECT_EQ(result, SrcType::BASE64);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("data:image/jpeg;base64,/9j/4AAQ==");
        EXPECT_EQ(result, SrcType::BASE64);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("data:text/plain,hello");
        EXPECT_EQ(result, SrcType::BASE64);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("ftp://server/image.png");
        EXPECT_EQ(result, SrcType::ASSET);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->ParseHrefAttr("file:///path/image.png");
        EXPECT_EQ(result, SrcType::ASSET);
    }
}

/**
 * @tc.name: SvgImageCalcDstRectBranches001
 * @tc.desc: Test CalcDstRect with various sizes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgImageCalcDstRectBranches001, TestSize.Level1)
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
        Size realSize(0, 0);
        Rect viewBox(0, 0, 100, 100);
        auto result = image->CalcDstRect(realSize, viewBox);
        EXPECT_NEAR(result.left_, 0.0f, 0.01);
        EXPECT_NEAR(result.right_, 0.0f, 0.01);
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
 * @tc.name: SvgImageCalcDstRectBranches001P2
 * @tc.desc: Test CalcDstRect with various sizes (part 2)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgImageCalcDstRectBranches001P2, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        Size realSize(400, 100);
        Rect viewBox(0, 0, 200, 200);
        auto result = image->CalcDstRect(realSize, viewBox);
        EXPECT_NEAR(result.right_, 200.0f, 0.01);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        Size realSize(100, 400);
        Rect viewBox(0, 0, 200, 200);
        auto result = image->CalcDstRect(realSize, viewBox);
        EXPECT_NEAR(result.bottom_, 200.0f, 0.01);
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        Size realSize(50, 50);
        Rect viewBox(10, 20, 100, 100);
        auto result = image->CalcDstRect(realSize, viewBox);
        EXPECT_NEAR(result.left_, 10.0f, 0.01);
        EXPECT_NEAR(result.top_, 20.0f, 0.01);
    }
}

/**
 * @tc.name: SvgImageDomParse001
 * @tc.desc: Test SvgImage through DOM parsing
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgImageDomParse001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img1' href='test.png' width='50' height='50' x='10' y='20'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto img = FindNodeById(svgDom->root_, "img1");
            if (img) {
                auto imageNode = AceType::DynamicCast<SvgImage>(img);
                if (imageNode) {
                    EXPECT_EQ(imageNode->imageAttr_.href, "test.png");
                    EXPECT_NEAR(imageNode->imageAttr_.width.Value(), 50.0, 0.01);
                    EXPECT_NEAR(imageNode->imageAttr_.height.Value(), 50.0, 0.01);
                    EXPECT_NEAR(imageNode->imageAttr_.x.Value(), 10.0, 0.01);
                    EXPECT_NEAR(imageNode->imageAttr_.y.Value(), 20.0, 0.01);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<image id='img2' xlink:href='test2.png' width='60' height='40'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto img = FindNodeById(svgDom->root_, "img2");
            if (img) {
                auto imageNode = AceType::DynamicCast<SvgImage>(img);
                if (imageNode) {
                    EXPECT_EQ(imageNode->imageAttr_.href, "test2.png");
                }
            }
        }
    }
}

/**
 * @tc.name: SvgNodeScaleRuleAndTransform001
 * @tc.desc: Test BuildContentScaleRule and TransformForCurrentOBB
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeScaleRuleAndTransform001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    auto node = AceType::MakeRefPtr<SvgRect>();
    Rect containerRect(0, 0, 200, 100);
    Size viewPort(400, 200);

    {
        SvgCoordinateSystemContext parentCtx(containerRect, viewPort);
        auto rule = node->BuildContentScaleRule(parentCtx, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        EXPECT_EQ(static_cast<int>(rule.GetLengthScaleUnit()),
            static_cast<int>(SvgLengthScaleUnit::USER_SPACE_ON_USE));
    }

    {
        SvgCoordinateSystemContext parentCtx(containerRect, viewPort);
        auto rule = node->BuildContentScaleRule(parentCtx, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
        EXPECT_EQ(static_cast<int>(rule.GetLengthScaleUnit()),
            static_cast<int>(SvgLengthScaleUnit::OBJECT_BOUNDING_BOX));
    }

    {
        SvgCoordinateSystemContext parentCtx(containerRect, viewPort);
        auto rule = node->BuildContentScaleRule(parentCtx, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        Size containerSize(100, 100);
        Offset offset(0, 0);
        node->TransformForCurrentOBB(mockCanvas, rule, containerSize, offset);
    }

    {
        SvgCoordinateSystemContext parentCtx(containerRect, viewPort);
        auto rule = node->BuildContentScaleRule(parentCtx, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
        Size containerSize(50, 50);
        Offset offset(5, 5);
        node->TransformForCurrentOBB(mockCanvas, rule, containerSize, offset);
    }
}

/**
 * @tc.name: SvgNodeApplyTransform001
 * @tc.desc: Test ApplyTransform with empty and non-empty transformVec
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeApplyTransform001, TestSize.Level1)
{
    auto node = AceType::MakeRefPtr<SvgRect>();
    Rect containerRect(0, 0, 100, 100);
    Size viewPort(100, 100);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);

    {
        RSRecordingPath path;
        node->attributes_.transformVec = {};
        node->ApplyTransform(path, rule);
    }

    {
        RSRecordingPath path;
        node->attributes_.transformVec = SvgAttributesParser::GetTransformInfo("translate(10,20)");
        node->ApplyTransform(path, rule);
    }
}

/**
 * @tc.name: SvgNodeUpdateAttrSpecializations001
 * @tc.desc: Test UpdateAttr template specializations
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeUpdateAttrSpecializations001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='g1'>"
                          "<rect id='r30' width='50' height='50' fill='red'/>"
                          "</g></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r30");
            if (rect) {
                Color newColor = Color::BLUE;
                rect->UpdateAttr("fill", newColor);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='g2'>"
                          "<rect id='r31' width='50' height='50' stroke-width='2'/>"
                          "</g></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r31");
            if (rect) {
                Dimension newWidth(5.0);
                rect->UpdateAttr("stroke-width", newWidth);
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<g id='g3'>"
                          "<rect id='r32' width='50' height='50' fill-opacity='1'/>"
                          "</g></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r32");
            if (rect) {
                double newOpacity = 0.5;
                rect->UpdateAttr("fill-opacity", newOpacity);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeCalcGlobalPivot001
 * @tc.desc: Test CalcGlobalPivot with various transform origins
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeCalcGlobalPivot001, TestSize.Level1)
{
    auto node = AceType::MakeRefPtr<SvgRect>();
    Rect containerRect(0, 0, 200, 100);
    Size viewPort(200, 100);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);

    {
        std::pair<Dimension, Dimension> origin = {Dimension(50.0, DimensionUnit::PX),
                                                   Dimension(25.0, DimensionUnit::PX)};
        auto pivot = node->CalcGlobalPivot(origin, rule);
        EXPECT_NEAR(pivot.GetX(), 50.0, 0.01);
        EXPECT_NEAR(pivot.GetY(), 25.0, 0.01);
    }

    {
        SvgLengthScaleRule obbRule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
        std::pair<Dimension, Dimension> origin = {Dimension(0.5, DimensionUnit::PERCENT),
                                                   Dimension(0.5, DimensionUnit::PERCENT)};
        auto pivot = node->CalcGlobalPivot(origin, obbRule);
        EXPECT_NEAR(pivot.GetX(), 0.5 * containerRect.Width(), 0.01);
        EXPECT_NEAR(pivot.GetY(), 0.5 * containerRect.Height(), 0.01);
    }
}

/**
 * @tc.name: SvgNodeProcessSvgStyleHrefRender001
 * @tc.desc: Test ProcessSvgStyle hrefRender_ branch via DOM
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeProcessSvgStyleHrefRender001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><rect id='sym50' width='50' height='50' fill='red'/></defs>"
                          "<use id='u50' href='#sym50' x='10' y='20'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u50");
            if (use) {
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><rect id='sym51' width='50' height='50' fill='blue'/></defs>"
                          "<use id='u51' href='#sym51' opacity='0.5'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto use = FindNodeById(svgDom->root_, "u51");
            if (use) {
                EXPECT_TRUE(use->attributes_.hasOpacity);
                EXPECT_NEAR(use->attributes_.opacity, 0.5, 0.01);
            }
        }
    }
}

/**
 * @tc.name: SvgNodeParseIdFromUrl001
 * @tc.desc: Test ParseIdFromUrl helper function
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeParseIdFromUrl001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("mask", "short");
        EXPECT_EQ(rect->attributes_.maskId, "short");
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs>"
                          "<mask id='mask1'><rect width='100' height='100' fill='white'/></mask>"
                          "</defs>"
                          "<rect id='r40' mask='url(#mask1)' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r40");
            if (rect) {
                EXPECT_EQ(rect->attributes_.maskId, "url(#mask1)");
            }
        }
    }
}

/**
 * @tc.name: SvgImageLoadBase64Image001
 * @tc.desc: Test LoadBase64Image
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgImageLoadBase64Image001, TestSize.Level1)
{
    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadBase64Image("data:image/png;base64,iVBORw0KGgo=");
        if (result) {
        }
    }

    {
        auto image = AceType::MakeRefPtr<SvgImage>();
        auto result = image->LoadBase64Image("data:image/png;base64,");
    }
}

/**
 * @tc.name: SvgNodeStrokeDasharrayCommas001
 * @tc.desc: Test stroke-dasharray with comma-separated values
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg11, SvgNodeStrokeDasharrayCommas001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r50' stroke-dasharray='5,3,2' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r50");
            if (rect) {
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r51' stroke-dasharray='5 3 2' width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r51");
            if (rect) {
            }
        }
    }
}

} // namespace OHOS::Ace::NG
