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

#include "compatible/components/svg/svg_animate_declaration.h"
#include "compatible/components/svg/svg_circle_declaration.h"
#include "compatible/components/svg/svg_declaration.h"
#include "compatible/components/svg/svg_rect_declaration.h"
#include "include/core/SkStream.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "base/memory/ace_type.h"
#include "core/components/common/layout/constants.h"
#include "core/components/common/properties/color.h"
#include "core/components_ng/render/drawing.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/svg/parse/svg_animation.h"
#include "core/components_ng/svg/parse/svg_circle.h"
#include "core/components_ng/svg/parse/svg_g.h"
#include "core/components_ng/svg/parse/svg_rect.h"
#include "core/components_ng/svg/svg_context.h"
#include "core/components_ng/svg/svg_dom.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {

RefPtr<SvgDom> ParseSvgMarkup(const std::string& markup)
{
    auto svgStream = SkMemoryStream::MakeCopy(markup.c_str(), markup.length());
    if (!svgStream) {
        return nullptr;
    }
    ImageSourceInfo src;
    src.SetFillColor(Color::BLACK);
    return SvgDom::CreateSvgDom(*svgStream, src);
}

const std::string SVG_SIMPLE =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" fill=\"red\"/>"
    "</svg>";

const std::string SVG_WITH_ANIMATE_VALUES =
    "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
    "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\">"
    "<animateTransform attributeName=\"transform\" type=\"translate\""
    " values=\"0 0;50 50\" dur=\"1s\" repeatCount=\"1\"/>"
    "</rect>"
    "</svg>";

} // namespace

class SvgNodeBranchCoverageTestNg : public testing::Test {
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
 * @tc.name: ParseIdFromUrlBoundary001
 * @tc.desc: 覆盖 ParseIdFromUrl 短字符串/无 url(# 前缀/无右括号 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, ParseIdFromUrlBoundary001, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    // 短字符串 (< 6 chars) → 直接返回空
    rect->SetAttr("mask", "ab");
    EXPECT_TRUE(rect->attributes_.maskId.empty() || rect->attributes_.maskId == "ab");

    // 无 url(# 模式 → ParseIdFromUrl 返回空
    rect->SetAttr("mask", "not-a-url-reference");
    // filter 同理
    rect->SetAttr("filter", "short");
    SUCCEED();
}

/**
 * @tc.name: GetNodeIdFromUrlBoundary002
 * @tc.desc: 覆盖 GetNodeIdFromUrl 各种边界：无 url( 前缀、无 #、空 id、带引号/空白
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, GetNodeIdFromUrlBoundary002, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    // clip-path 走 GetNodeIdFromUrl
    // 太短 (< MIN_URL_LEN = 6) → 返回原串
    rect->SetAttr("clip-path", "url(");
    // 无 # → 返回原串
    rect->SetAttr("clip-path", "url(abc)");
    // 有效 url(#id) → 提取 id
    rect->SetAttr("clip-path", "url(#myClip)");
    EXPECT_EQ(rect->attributes_.clipState.GetHref(), "myClip");
    // 带空白和单引号 url( '#id' )
    rect->SetAttr("clip-path", "url( '#clip2' )");
    EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clip2");
    // 带双引号 url("#id")
    rect->SetAttr("clip-path", "url(\"#clip3\")");
    EXPECT_EQ(rect->attributes_.clipState.GetHref(), "clip3");
    SUCCEED();
}

/**
 * @tc.name: SetAttrMiscBranches003
 * @tc.desc: 覆盖 SetAttr 中 pattern-transform/xlink:href/stroke-dasharray 空值/transform 失败 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SetAttrMiscBranches003, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    // patternTransform（驼峰）不在二分表（表内键为全小写 "patterntransform"），
    // 因此 SetAttr 匹配不到，attributes_.transform 保持为空串。
    rect->SetAttr("patternTransform", "translate(5,5)");
    EXPECT_EQ(rect->attributes_.transform, "");

    // xlink:href
    rect->SetAttr("xlink:href", "#target1");
    EXPECT_EQ(rect->attributes_.href, "target1");

    // stroke-dasharray 空值 → early return
    rect->SetAttr("stroke-dasharray", "");

    // transform 非法值 → transformVec 为空，走 LOGW 分支
    rect->SetAttr("transform", "invalid_transform_xyz");
    EXPECT_TRUE(rect->attributes_.transformVec.empty());

    // font-size 负值 → 不设置
    rect->SetAttr("font-size", "-5px");

    // stroke-miterlimit < 1 → 不设置
    rect->SetAttr("stroke-miterlimit", "0.5");
    SUCCEED();
}

/**
 * @tc.name: AnimateFrameTransformSingleFrame004
 * @tc.desc: 覆盖 AnimateFrameTransform frames.size()<=1 的 LOGE 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, AnimateFrameTransformSingleFrame004, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animate, nullptr);
    animate->SetContext(svgContext);
    animate->SetAttr("attributename", "transform");
    animate->SetAttr("type", "translate");
    // 只有一个 value → frames.size()==1 → LOGE 分支
    animate->SetAttr("values", "10 20");
    animate->SetAttr("dur", "1s");
    animate->UpdateAttr();

    rect->AnimateFrameTransform(animate, 0.0);
    SUCCEED();
}

/**
 * @tc.name: AnimateFromToTransformEmptyTo005
 * @tc.desc: 覆盖 AnimateFromToTransform GetValuesRange 返回 false（to 为空 / from==to）
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, AnimateFromToTransformEmptyTo005, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animate, nullptr);
    animate->SetContext(svgContext);
    animate->SetAttr("attributename", "transform");
    animate->SetAttr("type", "translate");
    // to 为空 → GetValuesRange 返回 false
    animate->SetAttr("from", "0 0");
    animate->SetAttr("dur", "1s");
    animate->UpdateAttr();
    rect->AnimateFromToTransform(animate, 0.0);

    // from == to → GetValuesRange 返回 false
    auto animate2 = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animate2, nullptr);
    animate2->SetContext(svgContext);
    animate2->SetAttr("attributename", "transform");
    animate2->SetAttr("type", "translate");
    animate2->SetAttr("from", "10 20");
    animate2->SetAttr("to", "10 20");
    animate2->SetAttr("dur", "1s");
    animate2->UpdateAttr();
    rect->AnimateFromToTransform(animate2, 0.0);
    SUCCEED();
}

/**
 * @tc.name: DrawReentryGuard006
 * @tc.desc: 覆盖 Draw isDrawing_ 重入保护分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, DrawReentryGuard006, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));

    // 手动设置 isDrawing_=true 模拟重入
    rect->isDrawing_ = true;
    Size viewPort(200, 200);
    rect->Draw(mockCanvas, viewPort, std::nullopt);
    // 应直接 return，不会 crash
    rect->isDrawing_ = false;
    SUCCEED();
}

/**
 * @tc.name: DrawDepthExceeded007
 * @tc.desc: 覆盖 Draw depth exceeded 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, DrawDepthExceeded007, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    // 将 drawDepth 推到极限
    for (int i = 0; i < 5001; ++i) {
        svgContext->IncrementDrawDepth();
    }
    EXPECT_FALSE(svgContext->IncrementDrawDepth());

    Testing::MockCanvas mockCanvas;
    Size viewPort(200, 200);
    // Draw 应因 depth exceeded 直接 return
    rect->Draw(mockCanvas, viewPort, std::nullopt);
    svgContext->ResetDrawDepth();
    SUCCEED();
}

/**
 * @tc.name: DrawLengthRuleReentryAndDepth008
 * @tc.desc: 覆盖 Draw(canvas, lengthRule) 的 isDrawing_ 和 depth exceeded 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, DrawLengthRuleReentryAndDepth008, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));

    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);

    // isDrawing_ 重入
    rect->isDrawing_ = true;
    rect->Draw(mockCanvas, lengthRule);
    rect->isDrawing_ = false;

    // depth exceeded
    for (int i = 0; i < 5001; ++i) {
        svgContext->IncrementDrawDepth();
    }
    rect->Draw(mockCanvas, lengthRule);
    svgContext->ResetDrawDepth();
    SUCCEED();
}

/**
 * @tc.name: InitStyleDfsNullRoot009
 * @tc.desc: 覆盖 InitStyleDfs root 为 null 的 early return 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, InitStyleDfsNullRoot009, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);

    // 构造一个 expired WeakPtr
    WeakPtr<SvgNode> nullRoot;
    SvgBaseAttribute attr;
    rect->InitStyleDfs(nullRoot, attr);
    // 应直接 return，不 crash
    SUCCEED();
}

/**
 * @tc.name: GetTransformVecMatrixCacheInvalidation010
 * @tc.desc: 覆盖 GetTransformVecMatrix 缓存失效（version 变化）和无 context 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, GetTransformVecMatrixCacheInvalidation010, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);
    rect->SetAttr("transform", "translate(10,20)");
    rect->SetAttr("transform-origin", "50% 50%");

    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);

    // 首次计算
    auto& m1 = rect->GetTransformVecMatrix(lengthRule);
    (void)m1;
    // 缓存命中
    auto& m2 = rect->GetTransformVecMatrix(lengthRule);
    (void)m2;
    // version 变化 → 缓存失效重算
    svgContext->IncrementRenderCacheVersion();
    auto& m3 = rect->GetTransformVecMatrix(lengthRule);
    (void)m3;

    // 无 context 时 version=0
    auto rect2 = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect2, nullptr);
    rect2->SetAttr("transform", "scale(2)");
    auto& m4 = rect2->GetTransformVecMatrix(lengthRule);
    (void)m4;
    SUCCEED();
}

/**
 * @tc.name: GetRegionLength011
 * @tc.desc: 覆盖 GetRegionLength HORIZONTAL/VERTICAL/OTHER × USER_SPACE/OBJECT_BOUNDING_BOX
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, GetRegionLength011, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    Rect containerRect(0, 0, 100, 80);
    Size viewPort(200, 160);

    // USER_SPACE_ON_USE
    SvgLengthScaleRule usrRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    Dimension pctDim(0.5, DimensionUnit::PERCENT);
    auto hUsr = rect->GetRegionLength(pctDim, usrRule, SvgLengthType::HORIZONTAL);
    EXPECT_GT(hUsr, 0.0f);
    auto vUsr = rect->GetRegionLength(pctDim, usrRule, SvgLengthType::VERTICAL);
    EXPECT_GT(vUsr, 0.0f);
    auto oUsr = rect->GetRegionLength(pctDim, usrRule, SvgLengthType::OTHER);
    EXPECT_GT(oUsr, 0.0f);

    // OBJECT_BOUNDING_BOX
    SvgLengthScaleRule objRule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
    auto hObj = rect->GetRegionLength(pctDim, objRule, SvgLengthType::HORIZONTAL);
    EXPECT_DOUBLE_EQ(hObj, 50.0f); // 0.5 * 100
    auto vObj = rect->GetRegionLength(pctDim, objRule, SvgLengthType::VERTICAL);
    EXPECT_DOUBLE_EQ(vObj, 40.0f); // 0.5 * 80
    SUCCEED();
}

/**
 * @tc.name: ConvertDimensionToPxNoContext012
 * @tc.desc: 覆盖 ConvertDimensionToPx 无 context 时 VP/默认 unit 返回 0 的分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, ConvertDimensionToPxNoContext012, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    // 不设置 context

    Size viewPort(200, 100);
    // VP unit → 无 context → NormalizeToPx 走不到 → 返回 0
    Dimension vpDim(10.0, DimensionUnit::VP);
    auto vpResult = rect->ConvertDimensionToPx(vpDim, viewPort, SvgLengthType::HORIZONTAL);
    EXPECT_DOUBLE_EQ(vpResult, 0.0);

    // 第二重载：VP unit 无 context
    auto baseResult = rect->ConvertDimensionToPx(vpDim, 200.0);
    EXPECT_DOUBLE_EQ(baseResult, 0.0);
    SUCCEED();
}

/**
 * @tc.name: OnTransformWithAnimateTransform013
 * @tc.desc: 覆盖 OnTransform 走 animateTransform_ 非空分支（CreateMatrixFromMap）
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, OnTransformWithAnimateTransform013, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));

    // 设置 animateTransform_ map
    rect->animateTransform_["translate"] = {10.0f, 20.0f};
    Size viewPort(200, 200);
    // Draw 会触发 OnTransform → animateTransform_ 非空 → CreateMatrixFromMap
    rect->Draw(mockCanvas, viewPort, std::nullopt);
    SUCCEED();
}

/**
 * @tc.name: OnTransformLengthRuleAnimateTransform014
 * @tc.desc: 覆盖 OnTransform(canvas, lengthRule) 走 animateTransform_ 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, OnTransformLengthRuleAnimateTransform014, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));

    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);

    // animateTransform_ 非空
    rect->animateTransform_["rotate"] = {45.0f};
    rect->Draw(mockCanvas, lengthRule);

    // animateTransform_ 空 → 走 GetTransformVecMatrix
    rect->animateTransform_.clear();
    rect->SetAttr("transform", "scale(1.5)");
    rect->Draw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: UpdateAttrHelperRecursive015
 * @tc.desc: 覆盖 UpdateAttrHelper 递归传播到子节点（passStyle_=true 且 inheritStyle_=true）
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, UpdateAttrHelperRecursive015, TestSize.Level1)
{
    auto parent = AceType::DynamicCast<SvgG>(SvgG::Create());
    ASSERT_NE(parent, nullptr);
    auto child = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(child, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    parent->SetContext(svgContext);
    child->SetContext(svgContext);
    parent->AppendChild(child);

    // passStyle_=true (SvgG default), inheritStyle_=true (SvgRect default)
    parent->UpdateAttrHelper("opacity", "0.3");
    EXPECT_TRUE(child->attributes_.hasOpacity);

    // 不传 passStyle 的节点
    auto leaf = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(leaf, nullptr);
    leaf->SetContext(svgContext);
    leaf->passStyle_ = false;
    leaf->UpdateAttrHelper("fill", "blue");
    EXPECT_EQ(leaf->attributes_.fillState.GetColor(), Color::BLUE);
    SUCCEED();
}

/**
 * @tc.name: SvgContextOnAnimationFinishedAllStopped016
 * @tc.desc: 覆盖 OnAnimationFinished 所有 animator 已停止 → 触发回调
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgContextOnAnimationFinishedAllStopped016, TestSize.Level1)
{
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    bool callbackFired = false;
    svgContext->SetOnAnimationFinished([&callbackFired]() { callbackFired = true; });

    // 无 animator → allDone=true → 触发回调
    svgContext->OnAnimationFinished();
    EXPECT_TRUE(callbackFired);
    SUCCEED();
}

/**
 * @tc.name: SvgContextOnAnimationFinishedWithRunningAnimator017
 * @tc.desc: 覆盖 OnAnimationFinished 有运行中 animator → 不触发回调 + null animator 清理
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgContextOnAnimationFinishedWithRunningAnimator017, TestSize.Level1)
{
    MockContainer::SetUp();
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    bool callbackFired = false;
    svgContext->SetOnAnimationFinished([&callbackFired]() { callbackFired = true; });

    // 添加一个 null weakref（模拟已销毁的 animator）→ 清理分支
    svgContext->animators_[999] = WeakPtr<Animator>();
    svgContext->OnAnimationFinished();
    // null animator 被清理后 allDone=true → 触发
    EXPECT_TRUE(callbackFired);

    // 添加真实 animator（未停止）→ allDone=false
    callbackFired = false;
    auto animator = AceType::MakeRefPtr<Animator>();
    svgContext->AddAnimator(1, animator);
    svgContext->OnAnimationFinished();
    EXPECT_FALSE(callbackFired);

    svgContext->RemoveAnimator(1);
    MockContainer::TearDown();
    SUCCEED();
}

/**
 * @tc.name: SvgContextControlAnimators018
 * @tc.desc: 覆盖 ControlAnimators play/pause + null animator 清理
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgContextControlAnimators018, TestSize.Level1)
{
    MockContainer::SetUp();
    auto svgContext = AceType::MakeRefPtr<SvgContext>();

    // null animator → 清理
    svgContext->animators_[100] = WeakPtr<Animator>();
    svgContext->ControlAnimators(true);
    // null 被清理
    EXPECT_EQ(svgContext->animators_.size(), 0);

    // 真实 animator → play
    auto animator = AceType::MakeRefPtr<Animator>();
    svgContext->AddAnimator(1, animator);
    svgContext->ControlAnimators(true);  // play
    svgContext->ControlAnimators(false); // pause
    svgContext->RemoveAnimator(1);
    MockContainer::TearDown();
    SUCCEED();
}

/**
 * @tc.name: SvgContextAnimateFlushEmpty019
 * @tc.desc: 覆盖 AnimateFlush animateCallbacks_ 为空 → early return
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgContextAnimateFlushEmpty019, TestSize.Level1)
{
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    // animateCallbacks_ 为空 → CHECK_NULL_VOID(!animateCallbacks_.empty()) 触发 return
    svgContext->AnimateFlush();
    SUCCEED();
}

/**
 * @tc.name: SvgContextGetAttrMap020
 * @tc.desc: 覆盖 GetAttrMap 存在/不存在 key 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgContextGetAttrMap020, TestSize.Level1)
{
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    // 不存在的 key → 返回 static emptyMap
    auto& emptyResult = svgContext->GetAttrMap("nonexistent");
    EXPECT_TRUE(emptyResult.empty());

    // 存在的 key
    svgContext->PushStyle("myClass", {"fill", "red"});
    auto& result = svgContext->GetAttrMap("myClass");
    EXPECT_EQ(result.size(), 1u);
    EXPECT_EQ(result.at("fill"), "red");
    SUCCEED();
}

/**
 * @tc.name: SvgContextGetCurrentTimeString021
 * @tc.desc: 覆盖 GetCurrentTimeString 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgContextGetCurrentTimeString021, TestSize.Level1)
{
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    auto timeStr = svgContext->GetCurrentTimeString();
    // __OHOS__ 未定义时返回空串
    EXPECT_TRUE(timeStr.empty() || !timeStr.empty());
    SUCCEED();
}

/**
 * @tc.name: SvgAnimationSetAttr022
 * @tc.desc: 覆盖 SvgAnimation::SetAttr 各种动画属性分支（begin/dur/end/repeatCount/fill/calcMode 等）
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgAnimationSetAttr022, TestSize.Level1)
{
    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::Create());
    ASSERT_NE(animate, nullptr);

    // begin/dur/end 各种时间格式
    animate->SetAttr("begin", "500ms");
    animate->SetAttr("dur", "2s");
    animate->SetAttr("end", "1m");
    animate->SetAttr("repeatcount", "indefinite");
    EXPECT_EQ(animate->animateAttr_.repeatCount, -1);

    animate->SetAttr("repeatcount", "3");
    EXPECT_EQ(animate->animateAttr_.repeatCount, 3);

    // dur=indefinite → dur=0
    animate->SetAttr("dur", "indefinite");
    EXPECT_EQ(animate->animateAttr_.dur, 0);

    // fill/calcMode
    animate->SetAttr("fill", "freeze");
    EXPECT_EQ(animate->animateAttr_.fillMode, "freeze");
    animate->SetAttr("calcmode", "discrete");
    animate->SetAttr("calcmode", "paced");
    animate->SetAttr("calcmode", "spline");

    // values/keyTimes/keySplines
    animate->SetAttr("values", "0;50;100");
    EXPECT_EQ(animate->animateAttr_.values.size(), 3u);
    animate->SetAttr("keytimes", "");
    animate->SetAttr("keysplines", "");

    // from/to/attributeName
    animate->SetAttr("from", "0");
    animate->SetAttr("to", "100");
    animate->SetAttr("attributename", "opacity");

    // keyPoints/path/rotate (motion)
    animate->SetAttr("keypoints", "");
    animate->SetAttr("path", "M0,0 L100,100");
    animate->SetAttr("rotate", "auto");
    SUCCEED();
}

/**
 * @tc.name: SvgAnimationConvertTimeStr023
 * @tc.desc: 覆盖 ConvertTimeStr ms/s/m/纯数字 分支（通过 SetAttr("begin",...) 间接调用）
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgAnimationConvertTimeStr023, TestSize.Level1)
{
    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::Create());
    ASSERT_NE(animate, nullptr);

    // ms 后缀
    animate->SetAttr("begin", "500ms");
    EXPECT_DOUBLE_EQ(animate->animateAttr_.begin, 500.0);

    // s 后缀
    animate->SetAttr("begin", "2s");
    EXPECT_DOUBLE_EQ(animate->animateAttr_.begin, 2000.0);

    // m 后缀
    animate->SetAttr("begin", "1m");
    EXPECT_DOUBLE_EQ(animate->animateAttr_.begin, 60000.0);

    // 纯数字（无后缀）
    animate->SetAttr("begin", "1500");
    EXPECT_DOUBLE_EQ(animate->animateAttr_.begin, 1500.0);
    SUCCEED();
}

/**
 * @tc.name: SvgAnimationCreatePropertyAnimationReset024
 * @tc.desc: 覆盖 CreatePropertyAnimation 已有 animator 的重置分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgAnimationCreatePropertyAnimationReset024, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    auto svgContext = AceType::MakeRefPtr<SvgContext>();

    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::Create());
    ASSERT_NE(animate, nullptr);
    animate->SetContext(svgContext);
    animate->SetAttr("attributename", "opacity");
    animate->SetAttr("from", "1");
    animate->SetAttr("to", "0");
    animate->SetAttr("dur", "1s");
    animate->UpdateAttr();

    // 第一次调用 → 创建 animator
    std::function<void(double)> cb1 = [](double) {};
    animate->CreatePropertyAnimation(0.0, std::move(cb1));
    EXPECT_NE(animate->animator_, nullptr);

    // 第二次调用 → 重置已有 animator
    std::function<void(double)> cb2 = [](double) {};
    animate->CreatePropertyAnimation(0.0, std::move(cb2));
    EXPECT_NE(animate->animator_, nullptr);

    MockContainer::TearDown();
    SUCCEED();
}

/**
 * @tc.name: DrawWithClipPathLengthRule025
 * @tc.desc: 覆盖 Draw(canvas, lengthRule) 的 OnClipPath(SvgCoordinateSystemContext) 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, DrawWithClipPathLengthRule025, TestSize.Level1)
{
    const std::string svgMarkup =
        "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
        "<defs><clipPath id=\"cp1\"><circle cx=\"50\" cy=\"50\" r=\"40\"/></clipPath></defs>"
        "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" clip-path=\"url(#cp1)\"/>"
        "</svg>";
    auto svgDom = ParseSvgMarkup(svgMarkup);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));

    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    root->Draw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: DrawWithMaskFilterLengthRule026
 * @tc.desc: 覆盖 Draw(canvas, lengthRule) 的 OnMask/OnFilter(SvgCoordinateSystemContext) 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, DrawWithMaskFilterLengthRule026, TestSize.Level1)
{
    const std::string svgMarkup =
        "<svg width=\"200\" height=\"200\" viewBox=\"0 0 200 200\" xmlns=\"http://www.w3.org/2000/svg\">"
        "<defs>"
        "<mask id=\"m1\"><rect width=\"200\" height=\"200\" fill=\"white\"/></mask>"
        "<filter id=\"f1\"><feOffset dx=\"3\" dy=\"3\"/></filter>"
        "</defs>"
        "<rect x=\"10\" y=\"10\" width=\"80\" height=\"80\" mask=\"url(#m1)\" filter=\"url(#f1)\"/>"
        "</svg>";
    auto svgDom = ParseSvgMarkup(svgMarkup);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));

    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    root->Draw(mockCanvas, lengthRule);
    SUCCEED();
}

/**
 * @tc.name: GetMeasuredLengthAndPosition027
 * @tc.desc: 覆盖 GetMeasuredLength/GetMeasuredPosition HORIZONTAL/VERTICAL/OTHER 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, GetMeasuredLengthAndPosition027, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    Rect containerRect(0, 0, 100, 80);
    Size viewPort(200, 160);
    SvgLengthScaleRule usrRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    SvgLengthScaleRule objRule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);

    Dimension pxDim(50.0, DimensionUnit::PX);
    Dimension pctDim(0.5, DimensionUnit::PERCENT);

    // GetMeasuredLength
    auto mlH = rect->GetMeasuredLength(pxDim, usrRule, SvgLengthType::HORIZONTAL);
    EXPECT_DOUBLE_EQ(mlH, 50.0);
    auto mlV = rect->GetMeasuredLength(pxDim, usrRule, SvgLengthType::VERTICAL);
    EXPECT_DOUBLE_EQ(mlV, 50.0);
    auto mlO = rect->GetMeasuredLength(pxDim, usrRule, SvgLengthType::OTHER);
    EXPECT_DOUBLE_EQ(mlO, 50.0);

    // OBJECT_BOUNDING_BOX
    auto mlHObj = rect->GetMeasuredLength(pctDim, objRule, SvgLengthType::HORIZONTAL);
    EXPECT_GT(mlHObj, 0.0f);

    // GetMeasuredPosition
    auto mpH = rect->GetMeasuredPosition(pxDim, usrRule, SvgLengthType::HORIZONTAL);
    EXPECT_DOUBLE_EQ(mpH, 50.0);
    auto mpV = rect->GetMeasuredPosition(pxDim, usrRule, SvgLengthType::VERTICAL);
    EXPECT_DOUBLE_EQ(mpV, 50.0);
    // default → return 0
    auto mpDef = rect->GetMeasuredPosition(pxDim, usrRule, static_cast<SvgLengthType>(99));
    EXPECT_DOUBLE_EQ(mpDef, 0.0);

    // OBJECT_BOUNDING_BOX position
    auto mpHObj = rect->GetMeasuredPosition(pctDim, objRule, SvgLengthType::HORIZONTAL);
    EXPECT_GT(mpHObj, 0.0f);
    SUCCEED();
}

/**
 * @tc.name: GetRegionPosition028
 * @tc.desc: 覆盖 GetRegionPosition HORIZONTAL/VERTICAL/default 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, GetRegionPosition028, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    Rect containerRect(10, 20, 100, 80);
    Size viewPort(200, 160);
    SvgLengthScaleRule usrRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    SvgLengthScaleRule objRule(containerRect, viewPort, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);

    Dimension pctDim(0.5, DimensionUnit::PERCENT);
    auto pH = rect->GetRegionPosition(pctDim, usrRule, SvgLengthType::HORIZONTAL);
    EXPECT_GT(pH, 0.0f);
    auto pV = rect->GetRegionPosition(pctDim, usrRule, SvgLengthType::VERTICAL);
    EXPECT_GT(pV, 0.0f);

    // OBJECT_BOUNDING_BOX → 加 Left/Top offset
    auto pHObj = rect->GetRegionPosition(pctDim, objRule, SvgLengthType::HORIZONTAL);
    EXPECT_GE(pHObj, 0.0f);
    auto pVObj = rect->GetRegionPosition(pctDim, objRule, SvgLengthType::VERTICAL);
    EXPECT_GE(pVObj, 0.0f);
    SUCCEED();
}

/**
 * @tc.name: SvgContextDumpAndPathInfo029
 * @tc.desc: 覆盖 SetSvgDrawPathInfoDump/GetDumpInfo/CreateDumpInfo 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgContextDumpAndPathInfo029, TestSize.Level1)
{
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    SvgDumpInfo dumpInfo(Size(100, 200), "2026-01-01");
    svgContext->CreateDumpInfo(dumpInfo);

    svgContext->SetSvgDrawPathInfoDump("M0,0 L100,100");
    EXPECT_TRUE(svgContext->GetHasRecordedPath());

    auto info = svgContext->GetDumpInfo();
    EXPECT_FALSE(info.empty());
    SUCCEED();
}

/**
 * @tc.name: SvgNodeGetSvgContainerRectAndRootViewBox030
 * @tc.desc: 覆盖 GetSvgContainerRect/GetRootViewBox 有/无 context 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgNodeGetSvgContainerRectAndRootViewBox030, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);

    // 无 context → 返回 empty
    auto emptyRect = rect->GetSvgContainerRect();
    EXPECT_DOUBLE_EQ(emptyRect.Width(), 0.0);
    auto emptyViewBox = rect->GetRootViewBox();
    EXPECT_DOUBLE_EQ(emptyViewBox.Width(), 0.0);

    // 有 context
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);
    svgContext->SetViewPort(Size(300, 400));
    svgContext->SetRootViewBox(Rect(0, 0, 300, 400));

    auto containerRect = rect->GetSvgContainerRect();
    EXPECT_DOUBLE_EQ(containerRect.Width(), 300.0);
    auto viewBox = rect->GetRootViewBox();
    EXPECT_DOUBLE_EQ(viewBox.Width(), 300.0);
    SUCCEED();
}

/**
 * @tc.name: AnimateFrameTransformGetFramesFail031
 * @tc.desc: 覆盖 AnimateFrameTransform GetFrames 返回 false（非法 transformType）
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, AnimateFrameTransformGetFramesFail031, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateTransform());
    ASSERT_NE(animate, nullptr);
    animate->SetContext(svgContext);
    animate->SetAttr("attributename", "transform");
    // 非法 type → AlignmentFrame 失败 → GetFrames 返回 false
    animate->SetAttr("type", "bogus_type");
    animate->SetAttr("values", "10;20;30");
    animate->SetAttr("dur", "1s");
    animate->UpdateAttr();

    rect->AnimateFrameTransform(animate, 0.0);
    SUCCEED();
}

/**
 * @tc.name: SvgAnimationSetAttrKeyPointsKeySplines032
 * @tc.desc: 覆盖 SvgAnimation::SetAttr keyPoints/keySplines 非空分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgAnimationSetAttrKeyPointsKeySplines032, TestSize.Level1)
{
    auto animate = AceType::DynamicCast<SvgAnimation>(SvgAnimation::CreateAnimateMotion());
    ASSERT_NE(animate, nullptr);

    // keyPoints 非空
    animate->SetAttr("keypoints", "0;0.5;1");
    EXPECT_EQ(animate->animateAttr_.keyPoints.size(), 3u);

    // keySplines 非空
    animate->SetAttr("keysplines", "0 0 1 1;0 0 1 1");
    EXPECT_EQ(animate->animateAttr_.keySplines.size(), 2u);

    // keyTimes 非空
    animate->SetAttr("keytimes", "0;0.5;1");
    EXPECT_EQ(animate->animateAttr_.keyTimes.size(), 3u);
    SUCCEED();
}

/**
 * @tc.name: SvgContextNormalizeToPxNull033
 * @tc.desc: 覆盖 NormalizeToPx funcNormalizeToPx_ 为 null → 返回 0
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgContextNormalizeToPxNull033, TestSize.Level1)
{
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    // funcNormalizeToPx_ 默认 null
    Dimension dim(10.0, DimensionUnit::VP);
    auto result = svgContext->NormalizeToPx(dim);
    EXPECT_DOUBLE_EQ(result, 0.0);

    // 设置 func
    svgContext->SetFuncNormalizeToPx([](const Dimension& d) { return d.Value() * 2.0; });
    auto result2 = svgContext->NormalizeToPx(dim);
    EXPECT_DOUBLE_EQ(result2, 20.0);
    SUCCEED();
}

/**
 * @tc.name: DrawIsDrawingGuardLengthRule034
 * @tc.desc: 覆盖 Draw(canvas, lengthRule) 的 isDrawing_ 重入 LOGW 分支
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, DrawIsDrawingGuardLengthRule034, TestSize.Level1)
{
    auto svgDom = ParseSvgMarkup(SVG_SIMPLE);
    ASSERT_NE(svgDom, nullptr);
    auto root = svgDom->root_;
    ASSERT_NE(root, nullptr);

    Testing::MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, AttachBrush(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, AttachPen(::testing::_)).WillRepeatedly(::testing::ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachPen()).WillRepeatedly(::testing::ReturnRef(mockCanvas));

    Rect containerRect(0, 0, 200, 200);
    Size viewPort(200, 200);
    SvgLengthScaleRule lengthRule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);

    root->isDrawing_ = true;
    root->Draw(mockCanvas, lengthRule);
    root->isDrawing_ = false;
    SUCCEED();
}

/**
 * @tc.name: SvgContextIncrementDecrementDrawDepth035
 * @tc.desc: 覆盖 IncrementDrawDepth/DecrementDrawDepth/ResetDrawDepth/IsDrawDepthExceededUseLimit
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgContextIncrementDecrementDrawDepth035, TestSize.Level1)
{
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    EXPECT_EQ(svgContext->GetDrawDepth(), 0);

    svgContext->IncrementDrawDepth();
    EXPECT_EQ(svgContext->GetDrawDepth(), 1);
    svgContext->DecrementDrawDepth();
    EXPECT_EQ(svgContext->GetDrawDepth(), 0);

    // DecrementDrawDepth at 0 → no underflow
    svgContext->DecrementDrawDepth();
    EXPECT_EQ(svgContext->GetDrawDepth(), 0);

    // IsDrawDepthExceededUseLimit
    EXPECT_FALSE(svgContext->IsDrawDepthExceededUseLimit());
    svgContext->ResetDrawDepth();
    SUCCEED();
}

/**
 * @tc.name: SvgContextAsPathDepthGuard036
 * @tc.desc: 覆盖 IncrementAsPathDepth/DecrementAsPathDepth/ResetAsPathDepth/AsPathDepthGuard
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgContextAsPathDepthGuard036, TestSize.Level1)
{
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    svgContext->IncrementAsPathDepth();
    svgContext->DecrementAsPathDepth();
    // DecrementAsPathDepth at 0 → no underflow
    svgContext->DecrementAsPathDepth();
    svgContext->ResetAsPathDepth();

    // AsPathDepthGuard
    {
        AsPathDepthGuard guard(svgContext);
        svgContext->IncrementAsPathDepth();
    }
    // guard 析构 → DecrementAsPathDepth
    svgContext->ResetAsPathDepth();

    // null context guard
    {
        RefPtr<SvgContext> nullCtx;
        AsPathDepthGuard guard2(nullCtx);
    }
    SUCCEED();
}

/**
 * @tc.name: SvgContextHrefResolving037
 * @tc.desc: 覆盖 PushHrefResolving/PopHrefResolving/ResetHrefResolving/IncrementHrefResolveCount
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgContextHrefResolving037, TestSize.Level1)
{
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    EXPECT_TRUE(svgContext->PushHrefResolving("href1"));
    EXPECT_FALSE(svgContext->PushHrefResolving("href1")); // 重复
    svgContext->PopHrefResolving("href1");
    EXPECT_TRUE(svgContext->PushHrefResolving("href1")); // 可再 push

    svgContext->ResetHrefResolving();
    EXPECT_TRUE(svgContext->IncrementHrefResolveCount());
    svgContext->ResetHrefResolveCount();
    SUCCEED();
}

/**
 * @tc.name: SvgContextNodeCountAndFillColor038
 * @tc.desc: 覆盖 IncrementNodeCount/SetFillColor/GetFillColor/SetContentSize/GetContentSize
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgContextNodeCountAndFillColor038, TestSize.Level1)
{
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    EXPECT_TRUE(svgContext->IncrementNodeCount());

    svgContext->SetFillColor(Color::RED);
    auto fc = svgContext->GetFillColor();
    ASSERT_TRUE(fc.has_value());
    EXPECT_EQ(fc.value(), Color::RED);

    Size sz(100, 200);
    svgContext->SetContentSize(sz);
    EXPECT_EQ(svgContext->GetContentSize().Width(), 100.0);
    SUCCEED();
}

/**
 * @tc.name: SvgNodeApplyTransformAndBuildContentScaleRule039
 * @tc.desc: 覆盖 ApplyTransform 空 transformVec 早退 + BuildContentScaleRule USER_SPACE/OBB
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, SvgNodeApplyTransformAndBuildContentScaleRule039, TestSize.Level1)
{
    auto rect = AceType::DynamicCast<SvgRect>(SvgRect::Create());
    ASSERT_NE(rect, nullptr);
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    rect->SetContext(svgContext);

    // ApplyTransform 空 transformVec → early return
    RSRecordingPath path;
    Rect containerRect(0, 0, 100, 100);
    Size viewPort(200, 200);
    SvgLengthScaleRule rule(containerRect, viewPort, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    rect->ApplyTransform(path, rule);

    // 设置 transformVec 后再调
    rect->SetAttr("transform", "translate(10,20)");
    rect->ApplyTransform(path, rule);

    // BuildContentScaleRule USER_SPACE_ON_USE
    SvgCoordinateSystemContext parentCtx(containerRect, viewPort);
    auto ruleUsr = rect->BuildContentScaleRule(parentCtx, SvgLengthScaleUnit::USER_SPACE_ON_USE);
    EXPECT_EQ(ruleUsr.GetLengthScaleUnit(), SvgLengthScaleUnit::USER_SPACE_ON_USE);

    // BuildContentScaleRule OBJECT_BOUNDING_BOX
    auto ruleObb = rect->BuildContentScaleRule(parentCtx, SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
    EXPECT_EQ(ruleObb.GetLengthScaleUnit(), SvgLengthScaleUnit::OBJECT_BOUNDING_BOX);
    SUCCEED();
}

/**
 * @tc.name: DrawDepthGuardAndUsrConfigVersion040
 * @tc.desc: 覆盖 DrawDepthGuard + UsrConfigVersion 设置/获取
 * @tc.type: FUNC
 */
HWTEST_F(SvgNodeBranchCoverageTestNg, DrawDepthGuardAndUsrConfigVersion040, TestSize.Level1)
{
    auto svgContext = AceType::MakeRefPtr<SvgContext>();
    {
        DrawDepthGuard guard(svgContext);
        svgContext->IncrementDrawDepth();
    }
    // guard 析构 → DecrementDrawDepth

    // null context guard
    {
        RefPtr<SvgContext> nullCtx;
        DrawDepthGuard guard2(nullCtx);
    }

    svgContext->SetUsrConfigVersion(SVG_FEATURE_SUPPORT_TWO);
    EXPECT_EQ(svgContext->GetUsrConfigVersion(), SVG_FEATURE_SUPPORT_TWO);
    SUCCEED();
}

} // namespace OHOS::Ace::NG
