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

#include "test/unittest/core/base/view_abstract_test_ng.h"

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const Dimension LPX_DIMEN { 10.0, DimensionUnit::LPX };
const Dimension PX_DIMEN { 10.0, DimensionUnit::PX };
const int32_t EDGE_COUNT = 4;

PaddingProperty MakePadding(const Dimension& dimension)
{
    PaddingProperty padding;
    padding.top = CalcLength(dimension);
    padding.bottom = CalcLength(dimension);
    padding.left = CalcLength(dimension);
    padding.right = CalcLength(dimension);
    return padding;
}

EdgesParam MakeEdges(const Dimension& dimension)
{
    EdgesParam edges;
    edges.top = dimension;
    edges.bottom = dimension;
    edges.left = dimension;
    edges.right = dimension;
    edges.start = dimension;
    edges.end = dimension;
    return edges;
}

/**
 * Only one edge is set, so each index short-circuits a different operand of the "any edge uses LPX" check.
 */
BorderWidthProperty MakeWidthWithSingleLpxEdge(int32_t edgeIndex)
{
    BorderWidthProperty width;
    if (edgeIndex == 0) {
        width.topDimen = LPX_DIMEN;
    } else if (edgeIndex == 1) {
        width.bottomDimen = LPX_DIMEN;
    } else if (edgeIndex == 2) {
        width.leftDimen = LPX_DIMEN;
    } else {
        width.rightDimen = LPX_DIMEN;
    }
    return width;
}

BorderRadiusProperty MakeRadiusWithSingleLpxEdge(int32_t edgeIndex)
{
    BorderRadiusProperty radius;
    if (edgeIndex == 0) {
        radius.radiusTopLeft = LPX_DIMEN;
    } else if (edgeIndex == 1) {
        radius.radiusTopRight = LPX_DIMEN;
    } else if (edgeIndex == 2) {
        radius.radiusBottomRight = LPX_DIMEN;
    } else {
        radius.radiusBottomLeft = LPX_DIMEN;
    }
    return radius;
}

/**
 * The dash gap, dash width and radius checks exist as a stack variant and two node variants.
 */
void CheckBorderDashGap(const RefPtr<FrameNode>& frameNode, const BorderWidthProperty& width)
{
    ViewAbstract::CheckBorderDashGapLPX(width);
    ViewAbstract::CheckNodeBorderDashGapLPX(frameNode, width);
    ViewAbstract::CheckNodeBorderDashGapLPX(AceType::RawPtr(frameNode), width);
}

void CheckBorderDashWidth(const RefPtr<FrameNode>& frameNode, const BorderWidthProperty& width)
{
    ViewAbstract::CheckBorderDashWidthLPX(width);
    ViewAbstract::CheckNodeBorderDashWidthLPX(frameNode, width);
    ViewAbstract::CheckNodeBorderDashWidthLPX(AceType::RawPtr(frameNode), width);
}

void CheckBorderRadius(const RefPtr<FrameNode>& frameNode, const BorderRadiusProperty& radius)
{
    ViewAbstract::CheckBorderRadiusLPX(radius);
    ViewAbstract::CheckNodeBorderRadiusLPX(frameNode, radius);
    ViewAbstract::CheckNodeBorderRadiusLPX(AceType::RawPtr(frameNode), radius);
}
} // namespace

class ViewAbstractTestLpxNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
};

void ViewAbstractTestLpxNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->pipelineContext_ = PipelineBase::GetCurrentContext();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    PipelineBase::GetCurrentContext()->SetThemeManager(themeManager);
    PipelineBase::GetCurrentContext()->SetEventManager(AceType::MakeRefPtr<EventManager>());
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<PopupTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<PopupTheme>()));
}

void ViewAbstractTestLpxNg::TearDownTestSuite()
{
    MockContainer::Current()->pipelineContext_ = nullptr;
    MockPipelineContext::TearDown();
}

void ViewAbstractTestLpxNg::SetUp()
{
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode("components", nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    stack->Push(frameNode);
}

void ViewAbstractTestLpxNg::TearDown()
{
    auto* stack = ViewStackProcessor::GetInstance();
    if (stack) {
        stack->ClearStack();
    }
}

/**
 * @tc.name: ViewAbstractLpxTest001
 * @tc.desc: CheckBorderWidthLPX and its node variants register and unregister the LPX attribute of each edge
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestLpxNg, ViewAbstractLpxTest001, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. every edge uses LPX
     * @tc.expected: the four border width attributes are registered
     */
    BorderWidthProperty lpxWidth;
    lpxWidth.SetBorderWidth(LPX_DIMEN);
    ViewAbstract::CheckBorderWidthLPX(lpxWidth);
    ViewAbstract::CheckNodeBorderWidthLPX(frameNode, lpxWidth);
    ViewAbstract::CheckNodeBorderWidthLPX(AceType::RawPtr(frameNode), lpxWidth);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_WIDTH_TOP), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_WIDTH_BOTTOM), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_WIDTH_LEFT), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_WIDTH_RIGHT), 1);

    /**
     * @tc.steps: step2. every edge is set but none uses LPX
     * @tc.expected: the attributes are unregistered
     */
    BorderWidthProperty pxWidth;
    pxWidth.SetBorderWidth(PX_DIMEN);
    ViewAbstract::CheckBorderWidthLPX(pxWidth);
    ViewAbstract::CheckNodeBorderWidthLPX(frameNode, pxWidth);
    ViewAbstract::CheckNodeBorderWidthLPX(AceType::RawPtr(frameNode), pxWidth);
    EXPECT_TRUE(frameNode->lpxAttributes_.empty());

    /**
     * @tc.steps: step3. no edge is set
     * @tc.expected: nothing is registered
     */
    BorderWidthProperty emptyWidth;
    ViewAbstract::CheckBorderWidthLPX(emptyWidth);
    ViewAbstract::CheckNodeBorderWidthLPX(frameNode, emptyWidth);
    ViewAbstract::CheckNodeBorderWidthLPX(AceType::RawPtr(frameNode), emptyWidth);
    EXPECT_TRUE(frameNode->lpxAttributes_.empty());
}

/**
 * @tc.name: ViewAbstractLpxTest002
 * @tc.desc: CheckBorderDashGapLPX and its node variants cover every operand of the LPX condition
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestLpxNg, ViewAbstractLpxTest002, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. no edge uses LPX
     * @tc.expected: neither the attribute nor the update callback is registered
     */
    BorderWidthProperty pxWidth;
    pxWidth.SetBorderWidth(PX_DIMEN);
    CheckBorderDashGap(frameNode, pxWidth);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_DASH_GAP), 0);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_BORDER_DASH_GAP), 0);

    /**
     * @tc.steps: step2. a different single edge uses LPX each time
     * @tc.expected: the attribute and the update callback are registered
     */
    for (int32_t edgeIndex = 0; edgeIndex < EDGE_COUNT; ++edgeIndex) {
        auto width = MakeWidthWithSingleLpxEdge(edgeIndex);
        CheckBorderDashGap(frameNode, width);
        EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_DASH_GAP), 1);
        EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_BORDER_DASH_GAP), 1);
    }
}

/**
 * @tc.name: ViewAbstractLpxTest003
 * @tc.desc: CheckBorderDashWidthLPX and its node variants cover every operand of the LPX condition
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestLpxNg, ViewAbstractLpxTest003, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. no edge uses LPX
     * @tc.expected: neither the attribute nor the update callback is registered
     */
    BorderWidthProperty pxWidth;
    pxWidth.SetBorderWidth(PX_DIMEN);
    CheckBorderDashWidth(frameNode, pxWidth);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_DASH_WIDTH), 0);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_BORDER_DASH_WIDTH), 0);

    /**
     * @tc.steps: step2. a different single edge uses LPX each time
     * @tc.expected: the attribute and the update callback are registered
     */
    for (int32_t edgeIndex = 0; edgeIndex < EDGE_COUNT; ++edgeIndex) {
        auto width = MakeWidthWithSingleLpxEdge(edgeIndex);
        CheckBorderDashWidth(frameNode, width);
        EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_DASH_WIDTH), 1);
        EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_BORDER_DASH_WIDTH), 1);
    }
}

/**
 * @tc.name: ViewAbstractLpxTest004
 * @tc.desc: CheckBorderRadiusLPX and its node variants cover every operand of the LPX condition
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestLpxNg, ViewAbstractLpxTest004, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. no corner uses LPX
     * @tc.expected: neither the attribute nor the update callback is registered
     */
    BorderRadiusProperty pxRadius;
    pxRadius.SetRadius(PX_DIMEN);
    CheckBorderRadius(frameNode, pxRadius);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_RADIUS), 0);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_BORDER_RADIUS), 0);

    /**
     * @tc.steps: step2. a different single corner uses LPX each time
     * @tc.expected: the attribute and the update callback are registered
     */
    for (int32_t edgeIndex = 0; edgeIndex < EDGE_COUNT; ++edgeIndex) {
        auto radius = MakeRadiusWithSingleLpxEdge(edgeIndex);
        CheckBorderRadius(frameNode, radius);
        EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_RADIUS), 1);
        EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_BORDER_RADIUS), 1);
    }
}

/**
 * @tc.name: ViewAbstractLpxTest005
 * @tc.desc: CheckPaddingLPX and CheckMarginLPX register and unregister the LPX attribute of each edge
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestLpxNg, ViewAbstractLpxTest005, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. every edge uses LPX
     * @tc.expected: the padding and margin attributes are registered
     */
    auto lpxPadding = MakePadding(LPX_DIMEN);
    ViewAbstract::CheckPaddingLPX(lpxPadding);
    ViewAbstract::CheckNodePaddingLPX(frameNode, lpxPadding);
    ViewAbstract::CheckNodePaddingLPX(AceType::RawPtr(frameNode), lpxPadding);
    ViewAbstract::CheckMarginLPX(lpxPadding);
    ViewAbstract::CheckNodeMarginLPX(frameNode, lpxPadding);
    ViewAbstract::CheckNodeMarginLPX(AceType::RawPtr(frameNode), lpxPadding);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_PADDING_TOP), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_PADDING_BOTTOM), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_PADDING_LEFT), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_PADDING_RIGHT), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_MARGIN_TOP), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_MARGIN_BOTTOM), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_MARGIN_LEFT), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_MARGIN_RIGHT), 1);

    /**
     * @tc.steps: step2. every edge is set but none uses LPX
     * @tc.expected: the attributes are unregistered
     */
    auto pxPadding = MakePadding(PX_DIMEN);
    ViewAbstract::CheckPaddingLPX(pxPadding);
    ViewAbstract::CheckNodePaddingLPX(frameNode, pxPadding);
    ViewAbstract::CheckNodePaddingLPX(AceType::RawPtr(frameNode), pxPadding);
    ViewAbstract::CheckMarginLPX(pxPadding);
    ViewAbstract::CheckNodeMarginLPX(frameNode, pxPadding);
    ViewAbstract::CheckNodeMarginLPX(AceType::RawPtr(frameNode), pxPadding);
    EXPECT_TRUE(frameNode->lpxAttributes_.empty());

    /**
     * @tc.steps: step3. no edge is set
     * @tc.expected: nothing is registered
     */
    PaddingProperty emptyPadding;
    ViewAbstract::CheckPaddingLPX(emptyPadding);
    ViewAbstract::CheckNodePaddingLPX(frameNode, emptyPadding);
    ViewAbstract::CheckNodePaddingLPX(AceType::RawPtr(frameNode), emptyPadding);
    ViewAbstract::CheckMarginLPX(emptyPadding);
    ViewAbstract::CheckNodeMarginLPX(frameNode, emptyPadding);
    ViewAbstract::CheckNodeMarginLPX(AceType::RawPtr(frameNode), emptyPadding);
    EXPECT_TRUE(frameNode->lpxAttributes_.empty());
}

/**
 * @tc.name: ViewAbstractLpxTest006
 * @tc.desc: CheckSafeAreaPaddingLPX and its node variants register and unregister the LPX attribute of each edge
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestLpxNg, ViewAbstractLpxTest006, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. every edge uses LPX
     * @tc.expected: the four safe area padding attributes are registered
     */
    auto lpxPadding = MakePadding(LPX_DIMEN);
    ViewAbstract::CheckSafeAreaPaddingLPX(lpxPadding);
    ViewAbstract::CheckNodeSafeAreaPaddingLPX(frameNode, lpxPadding);
    ViewAbstract::CheckNodeSafeAreaPaddingLPX(AceType::RawPtr(frameNode), lpxPadding);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SAFE_AREA_PADDING_TOP), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SAFE_AREA_PADDING_BOTTOM), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SAFE_AREA_PADDING_LEFT), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SAFE_AREA_PADDING_RIGHT), 1);

    /**
     * @tc.steps: step2. every edge is set but none uses LPX
     * @tc.expected: the attributes are unregistered
     */
    auto pxPadding = MakePadding(PX_DIMEN);
    ViewAbstract::CheckSafeAreaPaddingLPX(pxPadding);
    ViewAbstract::CheckNodeSafeAreaPaddingLPX(frameNode, pxPadding);
    ViewAbstract::CheckNodeSafeAreaPaddingLPX(AceType::RawPtr(frameNode), pxPadding);
    EXPECT_TRUE(frameNode->lpxAttributes_.empty());

    /**
     * @tc.steps: step3. no edge is set
     * @tc.expected: nothing is registered
     */
    PaddingProperty emptyPadding;
    ViewAbstract::CheckSafeAreaPaddingLPX(emptyPadding);
    ViewAbstract::CheckNodeSafeAreaPaddingLPX(frameNode, emptyPadding);
    ViewAbstract::CheckNodeSafeAreaPaddingLPX(AceType::RawPtr(frameNode), emptyPadding);
    EXPECT_TRUE(frameNode->lpxAttributes_.empty());
}

/**
 * @tc.name: ViewAbstractLpxTest007
 * @tc.desc: CheckPositionEdgesLPX and its node variants register and unregister the LPX attribute of each edge
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestLpxNg, ViewAbstractLpxTest007, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. every edge uses LPX
     * @tc.expected: the six position edge attributes are registered
     */
    auto lpxEdges = MakeEdges(LPX_DIMEN);
    ViewAbstract::CheckPositionEdgesLPX(lpxEdges);
    ViewAbstract::CheckNodePositionEdgesLPX(frameNode, lpxEdges);
    ViewAbstract::CheckNodePositionEdgesLPX(AceType::RawPtr(frameNode), lpxEdges);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_POSITION_EDGES_TOP), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_POSITION_EDGES_BOTTOM), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_POSITION_EDGES_LEFT), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_POSITION_EDGES_RIGHT), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_POSITION_EDGES_START), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_POSITION_EDGES_END), 1);

    /**
     * @tc.steps: step2. every edge is set but none uses LPX
     * @tc.expected: the attributes are unregistered
     */
    auto pxEdges = MakeEdges(PX_DIMEN);
    ViewAbstract::CheckPositionEdgesLPX(pxEdges);
    ViewAbstract::CheckNodePositionEdgesLPX(frameNode, pxEdges);
    ViewAbstract::CheckNodePositionEdgesLPX(AceType::RawPtr(frameNode), pxEdges);
    EXPECT_TRUE(frameNode->lpxAttributes_.empty());

    /**
     * @tc.steps: step3. no edge is set
     * @tc.expected: nothing is registered
     */
    EdgesParam emptyEdges;
    ViewAbstract::CheckPositionEdgesLPX(emptyEdges);
    ViewAbstract::CheckNodePositionEdgesLPX(frameNode, emptyEdges);
    ViewAbstract::CheckNodePositionEdgesLPX(AceType::RawPtr(frameNode), emptyEdges);
    EXPECT_TRUE(frameNode->lpxAttributes_.empty());
}

/**
 * @tc.name: ViewAbstractLpxTest008
 * @tc.desc: The LPX update callbacks of outer border width, clip shape and mask shape run on both sides of their checks
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestLpxNg, ViewAbstractLpxTest008, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step1. run the outer border width callback with a negative and a non-negative value
     * @tc.expected: the negative value is replaced by zero, the other one is kept
     */
    auto negativeFunc = ViewAbstract::GetOuterBorderWidthFuncForLPX(Dimension(-1.0, DimensionUnit::LPX));
    ASSERT_TRUE(static_cast<bool>(negativeFunc));
    negativeFunc();
    auto negativeWidth = renderContext->GetOuterBorderWidth();
    ASSERT_TRUE(negativeWidth.has_value());
    ASSERT_TRUE(negativeWidth->topDimen.has_value());
    EXPECT_EQ(negativeWidth->topDimen->Value(), 0.0f);
    auto positiveFunc = ViewAbstract::GetOuterBorderWidthFuncForLPX(LPX_DIMEN);
    ASSERT_TRUE(static_cast<bool>(positiveFunc));
    positiveFunc();
    auto positiveWidth = renderContext->GetOuterBorderWidth();
    ASSERT_TRUE(positiveWidth.has_value());
    ASSERT_TRUE(positiveWidth->topDimen.has_value());
    EXPECT_EQ(positiveWidth->topDimen->Value(), 10.0f);

    /**
     * @tc.steps: step2. run the clip shape callback before and after clip edge is set
     * @tc.expected: the clip shape is updated in both cases and clip edge is cleared when it was set
     */
    auto shape = AceType::MakeRefPtr<BasicShape>();
    auto clipShapeFunc = ViewAbstract::GetClipShapeFuncForLPX(shape);
    ASSERT_TRUE(static_cast<bool>(clipShapeFunc));
    clipShapeFunc();
    EXPECT_EQ(renderContext->GetClipShape(), shape);
    ViewAbstract::SetClipEdge(AceType::RawPtr(frameNode), true);
    ASSERT_TRUE(renderContext->GetClipEdge().has_value());
    EXPECT_TRUE(renderContext->GetClipEdge().value());
    clipShapeFunc();
    EXPECT_EQ(renderContext->GetClipShape(), shape);
    EXPECT_FALSE(renderContext->GetClipEdge().value());

    /**
     * @tc.steps: step3. run the mask shape callback while no progress mask is set
     * @tc.expected: the clip mask is updated
     */
    auto maskShapeFunc = ViewAbstract::GetMaskShapeFuncForLPX(shape);
    ASSERT_TRUE(static_cast<bool>(maskShapeFunc));
    maskShapeFunc();
    EXPECT_EQ(renderContext->GetClipMask(), shape);
}

/**
 * @tc.name: ViewAbstractLpxTest009
 * @tc.desc: SetShadowShapeLpxCallback registers the LPX update callback when width or height uses LPX
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestLpxNg, ViewAbstractLpxTest009, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. the width uses LPX
     * @tc.expected: the attribute and the update callback are registered
     */
    auto widthShape = AceType::MakeRefPtr<BasicShape>();
    widthShape->SetWidth(LPX_DIMEN);
    ViewAbstract::SetShadowShapeLpxCallback(AceType::RawPtr(frameNode), widthShape);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHADOW_SHAPE), 1);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_SHADOW_SHAPE), 1);

    /**
     * @tc.steps: step2. only the height uses LPX
     * @tc.expected: the attribute and the update callback stay registered
     */
    auto heightShape = AceType::MakeRefPtr<BasicShape>();
    heightShape->SetHeight(LPX_DIMEN);
    ViewAbstract::SetShadowShapeLpxCallback(AceType::RawPtr(frameNode), heightShape);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHADOW_SHAPE), 1);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_SHADOW_SHAPE), 1);

    /**
     * @tc.steps: step3. neither width nor height uses LPX
     * @tc.expected: the attribute and the update callback are unregistered
     */
    auto pxShape = AceType::MakeRefPtr<BasicShape>();
    pxShape->SetWidth(PX_DIMEN);
    pxShape->SetHeight(PX_DIMEN);
    ViewAbstract::SetShadowShapeLpxCallback(AceType::RawPtr(frameNode), pxShape);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHADOW_SHAPE), 0);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_SHADOW_SHAPE), 0);
}
} // namespace OHOS::Ace::NG
