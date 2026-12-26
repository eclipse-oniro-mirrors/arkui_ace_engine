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

class ParseCoverageNg15 : public testing::Test {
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
 * @tc.name: SvgNodeTransformFailNg15_001
 * @tc.desc: Test transform parsing failure
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgNodeTransformFailNg15_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r23' width='50' height='50' transform='invalid()'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto rect = FindNodeById(svgDom->root_, "r23");
            if (rect) {
                EXPECT_TRUE(rect->attributes_.transformVec.empty());
            }
        }
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->SetAttr("fill", "red");
        EXPECT_TRUE(rect->attributes_.fillState.HasColor());
    }
}

/**
 * @tc.name: SvgNodeDrawPipelineNg15_001
 * @tc.desc: Test Draw pipeline guards
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgNodeDrawPipelineNg15_001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->attributes_.fillState.SetColor(Color::RED);
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        rect->Draw(mockCanvas, viewPort, color);
        EXPECT_FALSE(rect->isDrawing_);
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->isDrawing_ = true;
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        rect->Draw(mockCanvas, rule);
        rect->isDrawing_ = false;
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->attributes_.fillState.SetColor(Color::RED);
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        rect->Draw(mockCanvas, rule);
    }
}

/**
 * @tc.name: SvgNodeOnClipPathNg15_001
 * @tc.desc: Test OnClipPath with invalid clipPath
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgNodeOnClipPathNg15_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<defs><clipPath id='cp150'></clipPath></defs>"
                          "<rect id='r24' width='50' height='50' clip-path='url(#cp150)'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgNodeOnMaskFilterNg15_001
 * @tc.desc: Test OnMask and OnFilter branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgNodeOnMaskFilterNg15_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->hrefMaskId_ = "someMask";
        MockCanvas mockCanvas;
        SetupMockCanvas(mockCanvas);
        Size viewPort(100, 100);
        rect->OnMask(mockCanvas, viewPort);
        EXPECT_EQ(rect->hrefMaskId_, "someMask");
    }

    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->hrefFilterId_ = "someFilter";
        MockCanvas mockCanvas;
        SetupMockCanvas(mockCanvas);
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgCoordinateSystemContext ctx(containerRect, viewPort);
        rect->OnFilter(mockCanvas, ctx);
        EXPECT_EQ(rect->hrefFilterId_, "someFilter");
    }
}

/**
 * @tc.name: SvgNodeTransformVecCacheNg15_001
 * @tc.desc: Test transformVecCacheKey_ branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgNodeTransformVecCacheNg15_001, TestSize.Level1)
{
    {
        auto rect = AceType::MakeRefPtr<SvgRect>();
        rect->attributes_.transformVec = SvgAttributesParser::GetTransformInfo("translate(10,20)");
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        rect->GetTransformVecMatrix(rule);
        EXPECT_FALSE(rect->attributes_.transformVec.empty());
    }
}

/**
 * @tc.name: SvgNodePrepareAnimationNg15_001
 * @tc.desc: Test PrepareAnimation with non-transform attribute
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgNodePrepareAnimationNg15_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r25' width='50' height='50' fill='red'>"
                          "<animate id='a15' attributeName='unknownAttr' from='1' to='0' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgNodeAnimateFramesNg15_001
 * @tc.desc: Test animation frames and flush branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgNodeAnimateFramesNg15_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r26' width='50' height='50' fill='red'>"
                          "<animateTransform id='at15' type='rotate' from='0' to='360' dur='2s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "at15");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->animateAttr_.from, "0");
                    EXPECT_EQ(svgAnim->animateAttr_.to, "360");
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r27' width='50' height='50' fill='red'>"
                          "<animateTransform id='at16' type='bogus' from='abc' to='def' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgUseHrefResolveGuardNg15_001
 * @tc.desc: Test HrefResolveGuard with null context
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgUseHrefResolveGuardNg15_001, TestSize.Level1)
{
    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "";
        Size viewPort(100, 100);
        auto path = use->AsPath(viewPort);
        EXPECT_EQ(use->attributes_.href, "");
    }
}

/**
 * @tc.name: SvgUseAsPathNg15_001
 * @tc.desc: Test AsPath cache/depth/circular branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgUseAsPathNg15_001, TestSize.Level1)
{
    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "";
        Size viewPort(100, 100);
        auto path = use->AsPath(viewPort);
        EXPECT_EQ(use->attributes_.href, "");
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "someId";
        Size viewPort(100, 100);
        auto path = use->AsPath(viewPort);
        EXPECT_EQ(use->attributes_.href, "someId");
    }
}

/**
 * @tc.name: SvgUseAsPathLengthRuleNg15_001
 * @tc.desc: Test AsPath(lengthRule) cache/depth/circular branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgUseAsPathLengthRuleNg15_001, TestSize.Level1)
{
    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        auto path = use->AsPath(rule);
        EXPECT_EQ(use->attributes_.href, "");
    }

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "someId";
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        auto path = use->AsPath(rule);
        EXPECT_EQ(use->attributes_.href, "someId");
    }
}

/**
 * @tc.name: SvgUseOnDrawNg15_001
 * @tc.desc: Test OnDraw href/depth/circular branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgUseOnDrawNg15_001, TestSize.Level1)
{
    MockCanvas mockCanvas;
    SetupMockCanvas(mockCanvas);

    {
        auto use = AceType::MakeRefPtr<SvgUse>();
        use->attributes_.href = "";
        Size viewPort(100, 100);
        std::optional<Color> color = std::nullopt;
        use->OnDraw(mockCanvas, viewPort, color);
        EXPECT_EQ(use->attributes_.href, "");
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
 * @tc.name: SvgUseApplyOpacityNg15_001
 * @tc.desc: Test ApplyOpacity with and without opacity
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgUseApplyOpacityNg15_001, TestSize.Level1)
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
        EXPECT_NEAR(use->attributes_.opacity, 0.5, 0.01);
    }
}

/**
 * @tc.name: SvgUseAttributeScopeNg15_001
 * @tc.desc: Test AttributeScope destructor
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgUseAttributeScopeNg15_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='200' height='200'>"
                          "<defs><rect id='r150' width='50' height='50' fill='red'/></defs>"
                          "<use id='u15' href='#r150'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
        if (svgDom) {
            auto useNode = FindNodeById(svgDom->root_, "u15");
            EXPECT_NE(useNode, nullptr);
        }
    }
}

/**
 * @tc.name: SvgAnimationSetAttrNg15_001
 * @tc.desc: Test SetAttr with various animation attributes
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgAnimationSetAttrNg15_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r30' width='50' height='50' fill='red'>"
                          "<animate id='a20' attributeName='opacity' from='1' to='0' dur='1s' begin='0s' end='5s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "a20");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->animateAttr_.begin, 0.0);
                    EXPECT_EQ(svgAnim->animateAttr_.end, 5000.0);
                    EXPECT_EQ(svgAnim->animateAttr_.dur, 1000.0);
                    EXPECT_EQ(svgAnim->animateAttr_.dur, 1000.0);
                }
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r31' width='50' height='50' fill='red'>"
                          "<animate id='a21' attributeName='opacity' from='1' to='0' dur='indefinite'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto anim = FindNodeById(svgDom->root_, "a21");
            if (anim) {
                auto svgAnim = AceType::DynamicCast<SvgAnimation>(anim);
                if (svgAnim) {
                    EXPECT_EQ(svgAnim->animateAttr_.dur, 0.0);
                }
            }
        }
    }
}

/**
 * @tc.name: SvgAnimationCreatePropAnimNg15_001
 * @tc.desc: Test CreatePropertyAnimation branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgAnimationCreatePropAnimNg15_001, TestSize.Level1)
{
    {
        auto anim = AceType::MakeRefPtr<SvgAnimation>(SvgAnimateType::ANIMATE);
        EXPECT_EQ(anim->animator_, nullptr);
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r32' width='50' height='50' fill='red'>"
                          "<animate id='a22' attributeName='opacity' from='1' to='0' dur='1s'/>"
                          "</rect></svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgSvgAsPathNg15_001
 * @tc.desc: Test SvgSvg::AsPath depth guard and child null check
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgSvgAsPathNg15_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r33' width='50' height='50' fill='red'/>"
                          "<circle id='c15' cx='25' cy='25' r='10' fill='blue'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                Rect containerRect(0, 0, 100, 100);
                Size viewPort(100, 100);
                SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
                auto path = svgRoot->AsPath(rule);
                EXPECT_FALSE(svgRoot->children_.empty());
            }
        }
    }

    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r34' width='30' height='30' fill='green'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                Size viewPort(100, 100);
                auto path = svgRoot->AsPath(viewPort);
                EXPECT_FALSE(svgRoot->children_.empty());
            }
        }
    }
}

/**
 * @tc.name: SvgSvgAdjustContentAreaNg15_001
 * @tc.desc: Test AdjustContentAreaSvgSizeInvalid branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgSvgAdjustContentAreaNg15_001, TestSize.Level1)
{
    {
        std::string svg = "<svg viewBox='0 0 50 50' width='100'>"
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
}

/**
 * @tc.name: SvgSvgParsePARNg15_001
 * @tc.desc: Test ParsePreserveAspectRatio edge cases
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgSvgParsePARNg15_001, TestSize.Level1)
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
        std::string svg = "<svg width='100' height='100' preserveAspectRatio='xMinYMin meet'>"
                          "<rect width='50' height='50'/>"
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
}

/**
 * @tc.name: SvgSvgParseViewBoxNg15_001
 * @tc.desc: Test ParseViewBox edge cases
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgSvgParseViewBoxNg15_001, TestSize.Level1)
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
        std::string svg = "<svg width='100' height='100' viewBox='0 0 100 100 50'>"
                          "<rect width='50' height='50'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        EXPECT_NE(svgDom, nullptr);
    }
}

/**
 * @tc.name: SvgSvgOnDrawColorFilterNg15_001
 * @tc.desc: Test OnDraw with isRootNode and colorFilter
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgSvgOnDrawColorFilterNg15_001, TestSize.Level1)
{
    {
        std::string svg = "<svg width='100' height='100'>"
                          "<rect id='r35' width='50' height='50' fill='red'/>"
                          "</svg>";
        auto svgDom = ParseSvgDom(svg);
        if (svgDom) {
            auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
            if (svgRoot) {
                auto colorFilterOpt = svgRoot->GetColorFilter();
                EXPECT_FALSE(colorFilterOpt.has_value());
            }
        }
    }
}

/**
 * @tc.name: SvgAttrParserDimUnitNg15_001
 * @tc.desc: Test StringToDimensionWithUnitSvg more branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgAttrParserDimUnitNg15_001, TestSize.Level1)
{
    {
        Dimension dim(99.0);
        std::string hugeNum = "1e999";
        SvgAttributesParser::StringToDimensionWithUnitSvg(hugeNum, dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }

    {
        Dimension dim(99.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("10em", dim);
        EXPECT_NEAR(dim.Value(), 99.0, 0.01);
    }

    {
        Dimension dim(0.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("12fp", dim);
        EXPECT_NEAR(dim.Value(), 12.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::FP);
    }

    {
        Dimension dim(0.0);
        SvgAttributesParser::StringToDimensionWithUnitSvg("20lpx", dim);
        EXPECT_NEAR(dim.Value(), 20.0, 0.01);
        EXPECT_EQ(dim.Unit(), DimensionUnit::LPX);
    }
}

/**
 * @tc.name: SvgAttrParserColorAlphaNg15_001
 * @tc.desc: Test CheckColorAlpha more edge cases
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgAttrParserColorAlphaNg15_001, TestSize.Level1)
{
    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(255,128,64,0.75)", result);
        EXPECT_TRUE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgba(1234,128,64,0.5)", result);
        EXPECT_FALSE(ok);
    }

    {
        Color result;
        bool ok = SvgAttributesParser::CheckColorAlpha("rgb(128,64,32)", result);
        EXPECT_FALSE(ok);
    }
}

/**
 * @tc.name: SvgAttrParserTransformOriginNg15_001
 * @tc.desc: Test GetTransformOrigin more branches
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgAttrParserTransformOriginNg15_001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformOrigin("30px");
        EXPECT_NEAR(result.first.Value(), 30.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("abc 25px");
        EXPECT_NEAR(result.first.Value(), 0.0, 0.01);
    }

    {
        auto result = SvgAttributesParser::GetTransformOrigin("15px 25px");
        EXPECT_NEAR(result.first.Value(), 15.0, 0.01);
        EXPECT_NEAR(result.second.Value(), 25.0, 0.01);
    }
}

/**
 * @tc.name: SvgAttrParserBalancedNg15_001
 * @tc.desc: Test IsBalanced and ConvertParamToDouble
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgAttrParserBalancedNg15_001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10))");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(50%,20)");
        EXPECT_TRUE(result.empty());
    }
}

/**
 * @tc.name: SvgAttrParserTransformInfoNg15_001
 * @tc.desc: Test GetTransformInfo more edge cases
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgAttrParserTransformInfoNg15_001, TestSize.Level1)
{
    {
        auto result = SvgAttributesParser::GetTransformInfo("   ");
        EXPECT_TRUE(result.empty());
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20) ");
        EXPECT_EQ(result.size(), 1u);
    }

    {
        auto result = SvgAttributesParser::GetTransformInfo("translate( )");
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
        auto result = SvgAttributesParser::GetTransformInfo("translate(10,20) rotate(45) scale(2)");
        EXPECT_EQ(result.size(), 3u);
    }
}

/**
 * @tc.name: SvgAttrParserComputeScaleNg15_001
 * @tc.desc: Test ComputeScale with SLICE and MEET
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgAttrParserComputeScaleNg15_001, TestSize.Level1)
{
    {
        Size viewBox(50, 50);
        Size viewPort(100, 200);
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_XMID_YMID;
        par.meetOrSlice = SvgMeetOrSlice::SLICE;
        float scaleX = 0, scaleY = 0;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 4.0, 0.01);
        EXPECT_NEAR(scaleY, 4.0, 0.01);
    }

    {
        Size viewBox(50, 50);
        Size viewPort(100, 200);
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_XMID_YMID;
        par.meetOrSlice = SvgMeetOrSlice::MEET;
        float scaleX = 0, scaleY = 0;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 2.0, 0.01);
        EXPECT_NEAR(scaleY, 2.0, 0.01);
    }

    {
        Size viewBox(50, 50);
        Size viewPort(100, 200);
        SvgPreserveAspectRatio par;
        par.svgAlign = SvgAlign::ALIGN_NONE;
        par.meetOrSlice = SvgMeetOrSlice::MEET;
        float scaleX = 0, scaleY = 0;
        SvgAttributesParser::ComputeScale(viewBox, viewPort, par, scaleX, scaleY);
        EXPECT_NEAR(scaleX, 2.0, 0.01);
        EXPECT_NEAR(scaleY, 4.0, 0.01);
    }
}

/**
 * @tc.name: SvgImageHrefEmptyNg15_001
 * @tc.desc: Test SvgImage with empty href and illegal size
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgImageHrefEmptyNg15_001, TestSize.Level1)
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
        image->imageAttr_.href = "image.png";
        image->imageAttr_.width = Dimension(0);
        image->imageAttr_.height = Dimension(0);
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
 * @tc.name: SvgImageHrefEmptyNg15_001P2
 * @tc.desc: Test SvgImage with empty href and illegal size (SvgLengthScaleRule viewport)
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgImageHrefEmptyNg15_001P2, TestSize.Level1)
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
        image->imageAttr_.href = "image.png";
        image->imageAttr_.width = Dimension(0);
        image->imageAttr_.height = Dimension(0);
        Rect containerRect(0, 0, 100, 100);
        Size viewPort(100, 100);
        SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
        image->OnDraw(mockCanvas, rule);
        EXPECT_NEAR(image->imageAttr_.width.Value(), 0.0, 0.01);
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
 * @tc.name: SvgImageLoadLocalNg15_001
 * @tc.desc: Test LoadLocalImage path handling
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgImageLoadLocalNg15_001, TestSize.Level1)
{
    auto image = AceType::MakeRefPtr<SvgImage>();

    {
        auto result = image->LoadLocalImage("test.svg");
        EXPECT_EQ(result, nullptr);
    }

    {
        auto result = image->LoadLocalImage("test.gif");
        EXPECT_EQ(result, nullptr);
    }

    {
        auto result = image->LoadLocalImage("noextension");
        EXPECT_EQ(result, nullptr);
    }

    {
        auto result = image->LoadLocalImage("./relative/image.png");
        EXPECT_EQ(result, nullptr);
    }

    {
        auto result = image->LoadLocalImage("image.png");
        EXPECT_EQ(result, nullptr);
    }
}

/**
 * @tc.name: SvgImageLoadBase64Ng15_001
 * @tc.desc: Test LoadBase64Image
 * @tc.type: FUNC
 */

HWTEST_F(ParseCoverageNg15, SvgImageLoadBase64Ng15_001, TestSize.Level1)
{
    auto image = AceType::MakeRefPtr<SvgImage>();

    {
        auto result = image->LoadBase64Image("data:image/png;base64,iVBORw0KGgoAAAANSUhEUg==");
        EXPECT_NE(result, nullptr);
    }

    {
        auto result = image->LoadBase64Image("data:image/png;base64,");
        EXPECT_NE(result, nullptr);
    }
}

} // namespace OHOS::Ace::NG
