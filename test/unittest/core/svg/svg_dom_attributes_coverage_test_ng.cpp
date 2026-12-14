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

#define PRIVATE public
#define PROTECTED public

#include "include/core/SkStream.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "base/memory/ace_type.h"
#include "core/components/common/properties/color.h"
#include "core/components_ng/render/drawing.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/svg/parse/svg_animation.h"
#include "core/components_ng/svg/parse/svg_circle.h"
#include "core/components_ng/svg/parse/svg_defs.h"
#include "core/components_ng/svg/parse/svg_g.h"
#include "core/components_ng/svg/parse/svg_gradient.h"
#include "core/components_ng/svg/parse/svg_linear_gradient.h"
#include "core/components_ng/svg/parse/svg_node.h"
#include "core/components_ng/svg/parse/svg_rect.h"
#include "core/components_ng/svg/parse/svg_stop.h"
#include "core/components_ng/svg/parse/svg_style.h"
#include "core/components_ng/svg/parse/svg_svg.h"
#include "core/components_ng/svg/parse/svg_attributes_parser.h"
#include "core/components_ng/svg/svg_context.h"
#include "core/components_ng/svg/svg_dom.h"
#include "core/image/image_source_info.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {

// 基础 SVG：触发 SvgDom ctor、CreateSvgDom、ParseSvg、TranslateSvgNode、FindAndCreateNode
const std::string BASIC_SVG =
    "<svg width=\"100\" height=\"100\" viewBox=\"0 0 100 100\">"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\"/>"
    "</svg>";

// 带 id 属性：触发 ParseIdAttr
const std::string ID_SVG =
    "<svg width=\"100\" height=\"100\">"
    "<rect id=\"myRect\" x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"blue\"/>"
    "</svg>";

// 带 style 内联属性：触发 ParseStyleAttr
const std::string INLINE_STYLE_SVG =
    "<svg width=\"100\" height=\"100\">"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" style=\"fill:green;stroke:black;stroke-width:2px\"/>"
    "</svg>";

// 带 <style> 块 + class 属性：触发 ParseCssStyle、ParseClassAttr、ParseCssAttrs、SplitString
const std::string CLASS_STYLE_SVG =
    "<svg width=\"100\" height=\"100\">"
    "<style>.cls1{fill:gold;stroke:maroon;stroke-width:2px;}.cls2{opacity:0.5;}</style>"
    "<rect x=\"10\" y=\"10\" width=\"30\" height=\"30\" class=\"cls1\"/>"
    "<circle cx=\"60\" cy=\"60\" r=\"20\" class=\"cls2\"/>"
    "</svg>";

// 多 class 名：触发 SplitStrWithLimit 多段分支
const std::string MULTI_CLASS_SVG =
    "<svg width=\"100\" height=\"100\">"
    "<style>.a{fill:red;}.b{stroke:blue;}</style>"
    "<rect x=\"0\" y=\"0\" width=\"50\" height=\"50\" class=\"a b\"/>"
    "</svg>";

// 带渐变 fill=url(#id)：触发 FindAndCreateNode 查找 linearGradient、ParseFillAttr url 分支
const std::string GRADIENT_FILL_SVG =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\">"
    "<defs><linearGradient id=\"grad1\" x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"0%\">"
    "<stop offset=\"0%\" style=\"stop-color:rgb(255,255,0);stop-opacity:1\"/>"
    "<stop offset=\"100%\" style=\"stop-color:rgb(255,0,0);stop-opacity:1\"/>"
    "</linearGradient></defs>"
    "<rect x=\"10\" y=\"10\" width=\"180\" height=\"180\" fill=\"url(#grad1)\"/>"
    "</svg>";

// 带 transform 属性：触发 GetTransformInfo 路径
const std::string TRANSFORM_SVG =
    "<svg width=\"200\" height=\"200\">"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" transform=\"translate(10,20) rotate(45)\"/>"
    "</svg>";

// 带 animate 元素：触发 isStatic_=false 分支
const std::string ANIMATE_SVG =
    "<svg width=\"100\" height=\"100\">"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\">"
    "<animate attributeName=\"width\" from=\"80\" to=\"40\" dur=\"1s\" repeatCount=\"1\"/>"
    "</rect>"
    "</svg>";

// 带 g 嵌套：触发 GetNodeCount 多层遍历
const std::string NESTED_G_SVG =
    "<svg width=\"200\" height=\"200\">"
    "<g><g><rect x=\"0\" y=\"0\" width=\"10\" height=\"10\" fill=\"red\"/>"
    "<circle cx=\"30\" cy=\"30\" r=\"5\" fill=\"blue\"/></g>"
    "<rect x=\"50\" y=\"50\" width=\"20\" height=\"20\" fill=\"green\"/></g>"
    "</svg>";

// 空 SVG（无子元素）
const std::string EMPTY_SVG =
    "<svg width=\"50\" height=\"50\"></svg>";

// 无效 SVG（解析失败）
const std::string INVALID_SVG = "this is not valid xml";

// 带 fillColor 覆盖的 SVG
const std::string FILL_OVERRIDE_SVG =
    "<svg width=\"100\" height=\"100\">"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\"/>"
    "</svg>";

RefPtr<SvgDom> CreateDomFromString(const std::string& svgStr, bool setFillColor = false)
{
    auto svgStream = SkMemoryStream::MakeCopy(svgStr.c_str(), svgStr.length());
    if (!svgStream) {
        return nullptr;
    }
    ImageSourceInfo src;
    if (setFillColor) {
        src.SetFillColor(Color::RED);
    }
    return SvgDom::CreateSvgDom(*svgStream, src);
}

} // namespace

class SvgDomAttributesCoverageTestNg : public testing::Test {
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
 * @tc.name: SvgDomCtorCreate001
 * @tc.desc: 触发 SvgDom 构造函数、CreateSvgDom、ParseSvg、TranslateSvgNode、FindAndCreateNode（基础 svg+rect）
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, SvgDomCtorCreate001, TestSize.Level1)
{
    //             L176 (TranslateSvgNode), L204 (FindAndCreateNode)
    auto svgDom = CreateDomFromString(BASIC_SVG);
    ASSERT_NE(svgDom, nullptr);
    EXPECT_NE(svgDom->root_, nullptr);
    EXPECT_NE(svgDom->svgContext_, nullptr);
    auto svgRoot = AceType::DynamicCast<SvgSvg>(svgDom->root_);
    EXPECT_NE(svgRoot, nullptr);
}

/**
 * @tc.name: SvgDomCreateInvalid002
 * @tc.desc: 无效 SVG 字符串，CreateSvgDom 返回 nullptr（ParseSvg 失败分支）
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, SvgDomCreateInvalid002, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(INVALID_SVG);
    EXPECT_EQ(svgDom, nullptr);
}

/**
 * @tc.name: ParseIdAttr003
 * @tc.desc: SVG 元素带 id 属性，触发 ParseIdAttr
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, ParseIdAttr003, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(ID_SVG);
    ASSERT_NE(svgDom, nullptr);
    // idMapper 中应存在 "myRect"
    auto node = svgDom->svgContext_->GetSvgNodeById("myRect");
    EXPECT_NE(node, nullptr);
}

/**
 * @tc.name: ParseFillAttrNoOverride004
 * @tc.desc: fill 属性无 fillColor 覆盖，走 else 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, ParseFillAttrNoOverride004, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(BASIC_SVG, false);
    ASSERT_NE(svgDom, nullptr);
}

/**
 * @tc.name: ParseFillAttrWithOverride005
 * @tc.desc: fill 属性有 fillColor 覆盖，走 if (fillColor_) 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, ParseFillAttrWithOverride005, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(FILL_OVERRIDE_SVG, true);
    ASSERT_NE(svgDom, nullptr);
}

/**
 * @tc.name: ParseClassAttr006
 * @tc.desc: SVG 带 <style> 块和 class 属性，触发 ParseCssStyle、ParseClassAttr
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, ParseClassAttr006, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(CLASS_STYLE_SVG);
    ASSERT_NE(svgDom, nullptr);
}

/**
 * @tc.name: ParseClassAttrMulti007
 * @tc.desc: 多 class 名（空格分隔），触发 SplitStrWithLimit 多次循环
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, ParseClassAttrMulti007, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(MULTI_CLASS_SVG);
    ASSERT_NE(svgDom, nullptr);
}

/**
 * @tc.name: ParseStyleAttr008
 * @tc.desc: 内联 style 属性，触发 ParseStyleAttr
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, ParseStyleAttr008, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(INLINE_STYLE_SVG);
    ASSERT_NE(svgDom, nullptr);
}

/**
 * @tc.name: SetAttrValue009
 * @tc.desc: 通过解析触发 SetAttrValue 的多个分支（class/fill/id/style/普通属性）
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, SetAttrValue009, TestSize.Level1)
{
    // 综合 SVG 包含 id、class、fill、style、transform（普通属性）
    const std::string comprehensiveSvg =
        "<svg width=\"100\" height=\"100\">"
        "<style>.myclass{opacity:0.8;}</style>"
        "<rect id=\"r1\" class=\"myclass\" x=\"10\" y=\"10\" width=\"80\" height=\"80\" "
        "fill=\"red\" style=\"stroke:blue\" transform=\"translate(5,5)\"/>"
        "</svg>";
    auto svgDom = CreateDomFromString(comprehensiveSvg);
    ASSERT_NE(svgDom, nullptr);
}

/**
 * @tc.name: SetAttrValueEmpty010
 * @tc.desc: 空 value 触发 SetAttrValue 的 value.empty() 早返回分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, SetAttrValueEmpty010, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(BASIC_SVG);
    ASSERT_NE(svgDom, nullptr);
    // 直接调用 SetAttrValue 空值
    auto rectNode = AceType::DynamicCast<SvgRect>(
        AceType::DynamicCast<SvgSvg>(svgDom->root_)->children_.at(0));
    if (rectNode) {
        svgDom->SetAttrValue("fill", "", rectNode);
    }
}

/**
 * @tc.name: InitStyles011
 * @tc.desc: 调用 InitStyles，触发 isStyleInited_ 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, InitStyles011, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(BASIC_SVG);
    ASSERT_NE(svgDom, nullptr);
    EXPECT_FALSE(svgDom->isStyleInited_);
    svgDom->InitStyles();
    EXPECT_TRUE(svgDom->isStyleInited_);
    // 第二次调用走 !isStyleInited_ == false 分支
    svgDom->InitStyles();
    EXPECT_TRUE(svgDom->isStyleInited_);
}

/**
 * @tc.name: InitStylesNullRoot012
 * @tc.desc: root_ 为 null 时 InitStyles 走 CHECK_NULL_VOID 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, InitStylesNullRoot012, TestSize.Level1)
{
    auto svgDom = AceType::MakeRefPtr<SvgDom>();
    svgDom->root_ = nullptr;
    svgDom->InitStyles();
    EXPECT_FALSE(svgDom->isStyleInited_);
}

/**
 * @tc.name: GetNodeCount013
 * @tc.desc: 调用 GetNodeCount 遍历嵌套节点树
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetNodeCount013, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(NESTED_G_SVG);
    ASSERT_NE(svgDom, nullptr);
    size_t count = svgDom->GetNodeCount();
    // svg + g + g + rect + circle + rect = 6
    EXPECT_GE(count, static_cast<size_t>(6));
}

/**
 * @tc.name: GetNodeCountNullRoot014
 * @tc.desc: root_ 为 null 时 GetNodeCount 返回 0
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetNodeCountNullRoot014, TestSize.Level1)
{
    auto svgDom = AceType::MakeRefPtr<SvgDom>();
    svgDom->root_ = nullptr;
    EXPECT_EQ(svgDom->GetNodeCount(), static_cast<size_t>(0));
}

/**
 * @tc.name: GetDumpInfo015
 * @tc.desc: 调用 GetDumpInfo（svgContext_ 非空分支）
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetDumpInfo015, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(BASIC_SVG);
    ASSERT_NE(svgDom, nullptr);
    std::string dumpInfo = svgDom->GetDumpInfo();
    // 不校验内容，只确保不崩溃
    SUCCEED();
}

/**
 * @tc.name: GetDumpInfoNullContext016
 * @tc.desc: svgContext_ 为 null 时 GetDumpInfo 返回空字符串
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetDumpInfoNullContext016, TestSize.Level1)
{
    auto svgDom = AceType::MakeRefPtr<SvgDom>();
    svgDom->svgContext_ = nullptr;
    std::string dumpInfo = svgDom->GetDumpInfo();
    EXPECT_EQ(dumpInfo, "");
}

/**
 * @tc.name: FitViewPort017
 * @tc.desc: 调用 FitViewPort，svgSize_ 有效分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, FitViewPort017, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(BASIC_SVG);
    ASSERT_NE(svgDom, nullptr);
    Size layout = {200, 200};
    svgDom->FitViewPort(layout);
    // svgSize_ 有效时应使用 svgSize_
    EXPECT_NE(svgDom->svgContext_->GetViewPort().Width(), 0.0f);
}

/**
 * @tc.name: FitViewPortInvalidSize018
 * @tc.desc: svgSize_ 无效时使用 layout 作为 viewPort
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, FitViewPortInvalidSize018, TestSize.Level1)
{
    auto svgDom = AceType::MakeRefPtr<SvgDom>();
    svgDom->svgSize_ = Size(-1, -1); // 无效
    svgDom->svgContext_ = AceType::MakeRefPtr<SvgContext>();
    Size layout = {300, 400};
    svgDom->FitViewPort(layout);
    EXPECT_FLOAT_EQ(svgDom->svgContext_->GetViewPort().Width(), 300.0f);
    EXPECT_FLOAT_EQ(svgDom->svgContext_->GetViewPort().Height(), 400.0f);
}

/**
 * @tc.name: SetFuncNormalizeToPx019
 * @tc.desc: 调用 SetFuncNormalizeToPx
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, SetFuncNormalizeToPx019, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(BASIC_SVG);
    ASSERT_NE(svgDom, nullptr);
    FuncNormalizeToPx func = [](const Dimension& dim) -> double {
        return dim.Value();
    };
    svgDom->SetFuncNormalizeToPx(std::move(func));
    SUCCEED();
}

/**
 * @tc.name: AnimationCallbacks020
 * @tc.desc: 调用 SetAnimationCallback、ControlAnimation、SetAnimationOnFinishCallback
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, AnimationCallbacks020, TestSize.Level1)
{
    //             L365 (SetAnimationOnFinishCallback)
    auto svgDom = CreateDomFromString(ANIMATE_SVG);
    ASSERT_NE(svgDom, nullptr);
    EXPECT_FALSE(svgDom->isStatic_.load());

    // SetAnimationCallback
    WeakPtr<CanvasImage> nullImage;
    svgDom->SetAnimationCallback([]() {}, nullImage);

    // ControlAnimation play/pause
    svgDom->ControlAnimation(true);
    svgDom->ControlAnimation(false);

    // SetAnimationOnFinishCallback
    svgDom->SetAnimationOnFinishCallback([]() {});
    SUCCEED();
}

/**
 * @tc.name: FindAndCreateNodeSvg2021
 * @tc.desc: SVG2 特性开启时 FindAndCreateNode 先查 TAG_FACTORIES_SVG2
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, FindAndCreateNodeSvg2021, TestSize.Level1)
{
    const std::string svg2Str =
        "<svg width=\"100\" height=\"100\">"
        "<defs><linearGradient id=\"g1\" x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"0%\">"
        "<stop offset=\"0%\" style=\"stop-color:red\"/>"
        "</linearGradient></defs>"
        "<rect x=\"0\" y=\"0\" width=\"100\" height=\"100\" fill=\"url(#g1)\"/>"
        "</svg>";
    auto svgStream = SkMemoryStream::MakeCopy(svg2Str.c_str(), svg2Str.length());
    ASSERT_NE(svgStream, nullptr);
    ImageSourceInfo src;
    src.SetSupportSvg2(true);
    auto svgDom = SvgDom::CreateSvgDom(*svgStream, src);
    ASSERT_NE(svgDom, nullptr);
    EXPECT_EQ(svgDom->svgContext_->GetUsrConfigVersion(), static_cast<uint32_t>(SVG_FEATURE_SUPPORT_TWO));
}

/**
 * @tc.name: FindAndCreateNodeUnknownTag022
 * @tc.desc: 未知标签名触发 FindAndCreateNode 返回 nullptr 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, FindAndCreateNodeUnknownTag022, TestSize.Level1)
{
    const std::string unknownTagSvg =
        "<svg width=\"100\" height=\"100\">"
        "<unknowntag x=\"10\" y=\"10\"/>"
        "<rect x=\"0\" y=\"0\" width=\"50\" height=\"50\" fill=\"red\"/>"
        "</svg>";
    auto svgDom = CreateDomFromString(unknownTagSvg);
    ASSERT_NE(svgDom, nullptr);
    // unknowntag 被跳过，rect 仍被创建
}

/**
 * @tc.name: GradientFill023
 * @tc.desc: fill=url(#id) 触发 FindAndCreateNode 查找 gradient 节点
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GradientFill023, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(GRADIENT_FILL_SVG);
    ASSERT_NE(svgDom, nullptr);
}

/**
 * @tc.name: TransformAttr024
 * @tc.desc: transform 属性通过 SetAttrValue 的默认分支设置到节点
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, TransformAttr024, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(TRANSFORM_SVG);
    ASSERT_NE(svgDom, nullptr);
}

/**
 * @tc.name: EmptySvg025
 * @tc.desc: 空 SVG（无子元素）仍可解析成功
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, EmptySvg025, TestSize.Level1)
{
    auto svgDom = CreateDomFromString(EMPTY_SVG);
    ASSERT_NE(svgDom, nullptr);
    EXPECT_EQ(svgDom->GetNodeCount(), static_cast<size_t>(1)); // 只有 svg 根节点
}


/**
 * @tc.name: GetLineCapStyle026
 * @tc.desc: 测试 GetLineCapStyle 三个分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetLineCapStyle026, TestSize.Level1)
{
    EXPECT_EQ(SvgAttributesParser::GetLineCapStyle("round"), LineCapStyle::ROUND);
    EXPECT_EQ(SvgAttributesParser::GetLineCapStyle("square"), LineCapStyle::SQUARE);
    EXPECT_EQ(SvgAttributesParser::GetLineCapStyle("butt"), LineCapStyle::BUTT);
    EXPECT_EQ(SvgAttributesParser::GetLineCapStyle("unknown"), LineCapStyle::BUTT);
}

/**
 * @tc.name: GetLineJoinStyle027
 * @tc.desc: 测试 GetLineJoinStyle 三个分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetLineJoinStyle027, TestSize.Level1)
{
    EXPECT_EQ(SvgAttributesParser::GetLineJoinStyle("bevel"), LineJoinStyle::BEVEL);
    EXPECT_EQ(SvgAttributesParser::GetLineJoinStyle("round"), LineJoinStyle::ROUND);
    EXPECT_EQ(SvgAttributesParser::GetLineJoinStyle("miter"), LineJoinStyle::MITER);
    EXPECT_EQ(SvgAttributesParser::GetLineJoinStyle("unknown"), LineJoinStyle::MITER);
}

/**
 * @tc.name: ParseColor028
 * @tc.desc: 测试 ParseColor 各分支：currentColor、命名色、hex、rgba magic、无效
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, ParseColor028, TestSize.Level1)
{
    Color color;
    // currentColor 分支
    EXPECT_TRUE(SvgAttributesParser::ParseColor("currentColor", color, false));
    EXPECT_EQ(color, Color::BLACK);
    // 命名色分支
    EXPECT_TRUE(SvgAttributesParser::ParseColor("red", color, false));
    // hex 分支
    EXPECT_TRUE(SvgAttributesParser::ParseColor("#FF0000", color, false));
    // rgba magic（featureEnable=true）
    EXPECT_TRUE(SvgAttributesParser::ParseColor("#FF000080", color, true));
    // 4位 hex rgba magic
    EXPECT_TRUE(SvgAttributesParser::ParseColor("#F008", color, true));
    // 无效颜色
    EXPECT_FALSE(SvgAttributesParser::ParseColor("notacolor", color, false));
}

/**
 * @tc.name: StringToDimensionWithUnitSvg029
 * @tc.desc: 测试 StringToDimensionWithUnitSvg 各分支：auto、%、px、vp、fp、lpx、无单位、无效
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, StringToDimensionWithUnitSvg029, TestSize.Level2)
{
    Dimension dim;

    // "auto" 分支
    SvgAttributesParser::StringToDimensionWithUnitSvg("auto", dim);
    EXPECT_EQ(dim, Dimension(0));

    // "%" 分支
    SvgAttributesParser::StringToDimensionWithUnitSvg("50%", dim);
    EXPECT_EQ(dim, Dimension(0.5, DimensionUnit::PERCENT));
    EXPECT_NEAR(dim.Value(), 0.5, 1e-6);

    // "px" 分支
    SvgAttributesParser::StringToDimensionWithUnitSvg("100px", dim);
    EXPECT_EQ(dim, Dimension(100.0, DimensionUnit::PX));

    // "vp" 分支
    SvgAttributesParser::StringToDimensionWithUnitSvg("20vp", dim);
    EXPECT_EQ(dim, Dimension(20.0, DimensionUnit::VP));

    // "fp" 分支
    SvgAttributesParser::StringToDimensionWithUnitSvg("14fp", dim);
    EXPECT_EQ(dim, Dimension(14.0, DimensionUnit::FP));

    // "lpx" 分支
    SvgAttributesParser::StringToDimensionWithUnitSvg("200lpx", dim);
    EXPECT_EQ(dim, Dimension(200.0, DimensionUnit::LPX));

    // 无单位（纯数字）分支
    SvgAttributesParser::StringToDimensionWithUnitSvg("42", dim);
    EXPECT_EQ(dim, Dimension(42.0, DimensionUnit::PX));

    // 无效单位分支
    Dimension dimBefore = dim;
    SvgAttributesParser::StringToDimensionWithUnitSvg("10em", dim);
    // 无效单位不修改 dim
    EXPECT_EQ(dim, dimBefore);

    // 空字符串 / 非数字
    SvgAttributesParser::StringToDimensionWithUnitSvg("", dim);
    SUCCEED();
}

/**
 * @tc.name: CheckColorAlpha030
 * @tc.desc: 测试 CheckColorAlpha 匹配和不匹配分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, CheckColorAlpha030, TestSize.Level1)
{
    Color result;
    // 有效 rgba
    EXPECT_TRUE(SvgAttributesParser::CheckColorAlpha("rgba(255,0,0,0.5)", result));
    // 有效 rgb（无 alpha，不匹配 regex）
    EXPECT_FALSE(SvgAttributesParser::CheckColorAlpha("rgb(255,0,0)", result));
    // 无效格式
    EXPECT_FALSE(SvgAttributesParser::CheckColorAlpha("not-a-color", result));
}

/**
 * @tc.name: GetTransformOrigin031
 * @tc.desc: 测试 GetTransformOrigin 各分支：空、单值、双值、三值
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetTransformOrigin031, TestSize.Level2)
{
    // 空字符串
    auto result0 = SvgAttributesParser::GetTransformOrigin("");
    EXPECT_EQ(result0.first, Dimension(0));
    EXPECT_EQ(result0.second, Dimension(0));

    // 单值
    auto result1 = SvgAttributesParser::GetTransformOrigin("10px");
    EXPECT_NEAR(result1.first.Value(), 10.0, 1e-3);

    // 双值
    auto result2 = SvgAttributesParser::GetTransformOrigin("10px 20px");
    EXPECT_NEAR(result2.first.Value(), 10.0, 1e-3);
    EXPECT_NEAR(result2.second.Value(), 20.0, 1e-3);

    // 三值（只取前两个）
    auto result3 = SvgAttributesParser::GetTransformOrigin("5px 15px 25px");
    EXPECT_NEAR(result3.first.Value(), 5.0, 1e-3);
    EXPECT_NEAR(result3.second.Value(), 15.0, 1e-3);
}

/**
 * @tc.name: GetTransformInfoTranslate032
 * @tc.desc: 测试 GetTransformInfo translate 解析
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetTransformInfoTranslate032, TestSize.Level1)
{
    // 也间接覆盖 IsBalanced(L418)、IsValidFuncType(L455)、ConvertParamToDouble(L437)
    auto result = SvgAttributesParser::GetTransformInfo("translate(10,20)");
    ASSERT_EQ(result.size(), static_cast<size_t>(1));
    EXPECT_EQ(result[0].funcType, "translate");
    ASSERT_EQ(result[0].paramVec.size(), static_cast<size_t>(2));
    EXPECT_NEAR(result[0].paramVec[0], 10.0, 1e-6);
    EXPECT_NEAR(result[0].paramVec[1], 20.0, 1e-6);
}

/**
 * @tc.name: GetTransformInfoRotate033
 * @tc.desc: 测试 GetTransformInfo rotate 解析
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetTransformInfoRotate033, TestSize.Level1)
{
    auto result = SvgAttributesParser::GetTransformInfo("rotate(45)");
    ASSERT_EQ(result.size(), static_cast<size_t>(1));
    EXPECT_EQ(result[0].funcType, "rotate");
    EXPECT_NEAR(result[0].paramVec[0], 45.0, 1e-6);
}

/**
 * @tc.name: GetTransformInfoScale034
 * @tc.desc: 测试 GetTransformInfo scale 解析
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetTransformInfoScale034, TestSize.Level1)
{
    auto result = SvgAttributesParser::GetTransformInfo("scale(1.5,0.8)");
    ASSERT_EQ(result.size(), static_cast<size_t>(1));
    EXPECT_EQ(result[0].funcType, "scale");
    ASSERT_EQ(result[0].paramVec.size(), static_cast<size_t>(2));
}

/**
 * @tc.name: GetTransformInfoMatrix035
 * @tc.desc: 测试 GetTransformInfo matrix 解析（6 参数）
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetTransformInfoMatrix035, TestSize.Level1)
{
    auto result = SvgAttributesParser::GetTransformInfo("matrix(1,0,0,1,10,20)");
    ASSERT_EQ(result.size(), static_cast<size_t>(1));
    EXPECT_EQ(result[0].funcType, "matrix");
    EXPECT_EQ(result[0].paramVec.size(), static_cast<size_t>(6));
}

/**
 * @tc.name: GetTransformInfoSkew036
 * @tc.desc: 测试 GetTransformInfo skewX/skewY 解析
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetTransformInfoSkew036, TestSize.Level1)
{
    auto resultX = SvgAttributesParser::GetTransformInfo("skewX(30)");
    ASSERT_EQ(resultX.size(), static_cast<size_t>(1));
    EXPECT_EQ(resultX[0].funcType, "skewX");

    auto resultY = SvgAttributesParser::GetTransformInfo("skewY(15)");
    ASSERT_EQ(resultY.size(), static_cast<size_t>(1));
    EXPECT_EQ(resultY[0].funcType, "skewY");
}

/**
 * @tc.name: GetTransformInfoMulti037
 * @tc.desc: 测试 GetTransformInfo 多变换组合
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetTransformInfoMulti037, TestSize.Level1)
{
    auto result = SvgAttributesParser::GetTransformInfo("translate(10,20) rotate(45) scale(2)");
    EXPECT_EQ(result.size(), static_cast<size_t>(3));
}

/**
 * @tc.name: GetTransformInfoEmpty038
 * @tc.desc: 测试 GetTransformInfo 空字符串和未平衡括号
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetTransformInfoEmpty038, TestSize.Level1)
{
    // 也覆盖 IsBalanced(L418) 的 false 分支
    auto resultEmpty = SvgAttributesParser::GetTransformInfo("");
    EXPECT_TRUE(resultEmpty.empty());

    auto resultUnbalanced = SvgAttributesParser::GetTransformInfo("translate(10,20");
    EXPECT_TRUE(resultUnbalanced.empty());
}

/**
 * @tc.name: GetTransformInfoInvalidFunc039
 * @tc.desc: 测试 GetTransformInfo 无效函数名
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetTransformInfoInvalidFunc039, TestSize.Level1)
{
    // 也覆盖 IsValidFuncType(L455) 的 false 分支
    auto result = SvgAttributesParser::GetTransformInfo("invalidFunc(10)");
    EXPECT_TRUE(result.empty());
}

/**
 * @tc.name: GetTransformInfoEmptyParams040
 * @tc.desc: 测试 GetTransformInfo 空参数
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetTransformInfoEmptyParams040, TestSize.Level1)
{
    auto result = SvgAttributesParser::GetTransformInfo("translate()");
    EXPECT_TRUE(result.empty());
}

/**
 * @tc.name: GetTransformInfoPercentParam041
 * @tc.desc: 测试 GetTransformInfo 百分号参数（ConvertParamToDouble 返回 false）
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetTransformInfoPercentParam041, TestSize.Level1)
{
    auto result = SvgAttributesParser::GetTransformInfo("translate(50%)");
    EXPECT_TRUE(result.empty());
}

/**
 * @tc.name: GetTransformInfoSpaceSep042
 * @tc.desc: 测试 GetTransformInfo 空格分隔参数
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, GetTransformInfoSpaceSep042, TestSize.Level1)
{
    auto result = SvgAttributesParser::GetTransformInfo("translate(10 20)");
    ASSERT_EQ(result.size(), static_cast<size_t>(1));
    EXPECT_EQ(result[0].funcType, "translate");
    ASSERT_EQ(result[0].paramVec.size(), static_cast<size_t>(2));
}


/**
 * @tc.name: ParseCssStyle043
 * @tc.desc: 测试 ParseCssStyle 正常解析 CSS 样式块
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, ParseCssStyle043, TestSize.Level1)
{
    // 也覆盖 SplitString(L77)、ParseCssAttrs(L65)
    std::vector<std::pair<std::string, std::pair<std::string, std::string>>> collected;
    PushAttr callback = [&collected](const std::string& styleName,
                                      const std::pair<std::string, std::string>& attrPair) {
        collected.emplace_back(styleName, attrPair);
    };
    std::string css = ".cls1{fill:red;stroke:blue;}";
    SvgStyle::ParseCssStyle(css, callback);
    EXPECT_GE(collected.size(), static_cast<size_t>(2));
}

/**
 * @tc.name: ParseCssStyleNullCallback044
 * @tc.desc: 测试 ParseCssStyle null callback 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, ParseCssStyleNullCallback044, TestSize.Level1)
{
    PushAttr nullCallback = nullptr;
    SvgStyle::ParseCssStyle(".cls{fill:red;}", nullCallback);
    SUCCEED();
}

/**
 * @tc.name: ParseCssStyleEmpty045
 * @tc.desc: 测试 ParseCssStyle 空字符串和纯空白
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, ParseCssStyleEmpty045, TestSize.Level1)
{
    PushAttr callback = [](const std::string&, const std::pair<std::string, std::string>&) {};
    SvgStyle::ParseCssStyle("", callback);
    SvgStyle::ParseCssStyle("   ", callback);
    SUCCEED();
}

/**
 * @tc.name: ParseCssStyleMultiSelector046
 * @tc.desc: 测试 ParseCssStyle 多选择器（逗号分隔）
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, ParseCssStyleMultiSelector046, TestSize.Level1)
{
    std::vector<std::pair<std::string, std::pair<std::string, std::string>>> collected;
    PushAttr callback = [&collected](const std::string& styleName,
                                      const std::pair<std::string, std::string>& attrPair) {
        collected.emplace_back(styleName, attrPair);
    };
    std::string css = ".cls1,.cls2{fill:red;}";
    SvgStyle::ParseCssStyle(css, callback);
    // 应有两个选择器各一个属性
    EXPECT_GE(collected.size(), static_cast<size_t>(2));
}

/**
 * @tc.name: SplitString047
 * @tc.desc: 测试 SplitString 各分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, SplitString047, TestSize.Level1)
{
    // 正常分割
    auto result1 = SvgStyle::SplitString("a.b.c", ".");
    EXPECT_EQ(result1.size(), static_cast<size_t>(3));

    // 无匹配
    auto result2 = SvgStyle::SplitString("abc", ".");
    EXPECT_EQ(result2.size(), static_cast<size_t>(1));

    // maxCount 限制
    auto result3 = SvgStyle::SplitString("a.b.c.d.e", ".", 2);
    EXPECT_EQ(result3.size(), static_cast<size_t>(2));

    // 空字符串
    auto result4 = SvgStyle::SplitString("", ".");
    EXPECT_EQ(result4.size(), static_cast<size_t>(0));

    // 末尾有分隔符
    auto result5 = SvgStyle::SplitString("a.b.", ".");
    EXPECT_GE(result5.size(), static_cast<size_t>(2));
}

/**
 * @tc.name: ParseCssAttrs048
 * @tc.desc: 测试 ParseCssAttrs 正常和异常分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgDomAttributesCoverageTestNg, ParseCssAttrs048, TestSize.Level1)
{
    std::vector<std::pair<std::string, std::string>> collected;
    PushAttr callback = [&collected](const std::string& styleName,
                                      const std::pair<std::string, std::string>& attrPair) {
        collected.emplace_back(attrPair);
    };

    // 正常属性
    SvgStyle::ParseCssAttrs("cls", "fill:red;stroke:blue;", callback);
    EXPECT_EQ(collected.size(), static_cast<size_t>(2));

    // 无效属性（无冒号，SplitString 返回 size != 2）
    collected.clear();
    SvgStyle::ParseCssAttrs("cls", "invalidattr;", callback);
    EXPECT_EQ(collected.size(), static_cast<size_t>(0));

    // 多余冒号
    collected.clear();
    SvgStyle::ParseCssAttrs("cls", "a:b:c;", callback);
    EXPECT_EQ(collected.size(), static_cast<size_t>(0));
}

} // namespace OHOS::Ace::NG
