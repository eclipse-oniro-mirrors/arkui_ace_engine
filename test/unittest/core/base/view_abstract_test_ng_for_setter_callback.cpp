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

#include "core/components_ng/property/progress_mask_property.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const Dimension LPX_DIMEN { 10.0, DimensionUnit::LPX };
const Dimension PX_DIMEN { 10.0, DimensionUnit::PX };
const int32_t EDGE_COUNT = 4;

BorderRadiusProperty MakeOuterRadiusWithSingleLpxEdge(int32_t edgeIndex)
{
    BorderRadiusProperty radius;
    if (edgeIndex == 0) {
        radius.radiusTopLeft = LPX_DIMEN;
    } else if (edgeIndex == 1) {
        radius.radiusTopRight = LPX_DIMEN;
    } else if (edgeIndex == 2) {
        radius.radiusBottomRight = LPX_DIMEN;
    } else if (edgeIndex == 3) {
        radius.radiusBottomLeft = LPX_DIMEN;
    } else {
        radius.SetRadius(PX_DIMEN);
    }
    return radius;
}

BorderWidthProperty MakeOuterWidthWithSingleLpxEdge(int32_t edgeIndex)
{
    BorderWidthProperty width;
    if (edgeIndex == 0) {
        width.leftDimen = LPX_DIMEN;
    } else if (edgeIndex == 1) {
        width.topDimen = LPX_DIMEN;
    } else if (edgeIndex == 2) {
        width.rightDimen = LPX_DIMEN;
    } else if (edgeIndex == 3) {
        width.bottomDimen = LPX_DIMEN;
    } else {
        width.SetBorderWidth(PX_DIMEN);
    }
    return width;
}

PixStretchEffectOption MakeStretchWithSingleLpxEdge(int32_t edgeIndex)
{
    PixStretchEffectOption option;
    if (edgeIndex == 0) {
        option.left = LPX_DIMEN;
    } else if (edgeIndex == 1) {
        option.top = LPX_DIMEN;
    } else if (edgeIndex == 2) {
        option.right = LPX_DIMEN;
    } else if (edgeIndex == 3) {
        option.bottom = LPX_DIMEN;
    } else {
        option.left = PX_DIMEN;
        option.top = PX_DIMEN;
        option.right = PX_DIMEN;
        option.bottom = PX_DIMEN;
    }
    return option;
}

/**
 * Calls the stack variant and the node variant of a setter first with a value without LPX and then with a
 * different single LPX edge each time, so every operand of the "any edge uses LPX" condition of the setter
 * decides the result once.
 */
template<typename T>
void CallSettersWithSingleLpxEdges(const std::function<void(const T&)>& stackSetter,
    const std::function<void(const T&)>& nodeSetter, const RefPtr<FrameNode>& frameNode, LpxAttribute attribute,
    const std::function<T(int32_t)>& makeValue)
{
    T plainValue = makeValue(-1);
    stackSetter(plainValue);
    nodeSetter(plainValue);
    EXPECT_EQ(frameNode->lpxAttributes_.count(attribute), 0);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(attribute), 0);
    for (int32_t edgeIndex = 0; edgeIndex < EDGE_COUNT; ++edgeIndex) {
        T value = makeValue(edgeIndex);
        stackSetter(value);
        nodeSetter(value);
        EXPECT_EQ(frameNode->lpxAttributes_.count(attribute), 1);
        EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(attribute), 1);
    }
}
} // namespace

class ViewAbstractTestSetterCallbackNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
};

void ViewAbstractTestSetterCallbackNg::SetUpTestSuite()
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

void ViewAbstractTestSetterCallbackNg::TearDownTestSuite()
{
    MockContainer::Current()->pipelineContext_ = nullptr;
    MockPipelineContext::TearDown();
}

void ViewAbstractTestSetterCallbackNg::SetUp()
{
    g_isConfigChangePerform = false;
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode("components", nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    stack->Push(frameNode);
}

void ViewAbstractTestSetterCallbackNg::TearDown()
{
    g_isConfigChangePerform = false;
    auto* stack = ViewStackProcessor::GetInstance();
    if (stack) {
        stack->ClearStack();
    }
}

/**
 * @tc.name: ViewAbstractSetterCallbackTest001
 * @tc.desc: SetOuterBorderRadius and SetOuterBorderWidth register the LPX update callback for every single LPX edge
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestSetterCallbackNg, ViewAbstractSetterCallbackTest001, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. the outer border radius uses no LPX corner and then a different single LPX corner
     * @tc.expected: the attribute and the update callback are registered only for the LPX corners
     */
    CallSettersWithSingleLpxEdges<BorderRadiusProperty>(
        [](const BorderRadiusProperty& radius) { ViewAbstract::SetOuterBorderRadius(radius); },
        [frameNode](const BorderRadiusProperty& radius) {
            ViewAbstract::SetOuterBorderRadius(AceType::RawPtr(frameNode), radius);
        },
        frameNode, LpxAttribute::LPX_OUTER_BORDER_RADIUS, MakeOuterRadiusWithSingleLpxEdge);

    /**
     * @tc.steps: step2. the outer border width uses no LPX edge and then a different single LPX edge
     * @tc.expected: the attribute and the update callback are registered only for the LPX edges
     */
    CallSettersWithSingleLpxEdges<BorderWidthProperty>(
        [](const BorderWidthProperty& width) { ViewAbstract::SetOuterBorderWidth(width); },
        [frameNode](const BorderWidthProperty& width) {
            ViewAbstract::SetOuterBorderWidth(AceType::RawPtr(frameNode), width);
        },
        frameNode, LpxAttribute::LPX_OUTER_BORDER_WIDTH, MakeOuterWidthWithSingleLpxEdge);
}

/**
 * @tc.name: ViewAbstractSetterCallbackTest002
 * @tc.desc: SetPixelStretchEffect registers the LPX update callback for every single LPX edge
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestSetterCallbackNg, ViewAbstractSetterCallbackTest002, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. the pixel stretch effect uses no LPX edge and then a different single LPX edge
     * @tc.expected: the attribute is registered only for the LPX edges
     */
    CallSettersWithSingleLpxEdges<PixStretchEffectOption>(
        [](const PixStretchEffectOption& option) {
            PixStretchEffectOption value = option;
            ViewAbstract::SetPixelStretchEffect(value);
        },
        [frameNode](const PixStretchEffectOption& option) {
            PixStretchEffectOption value = option;
            ViewAbstract::SetPixelStretchEffect(AceType::RawPtr(frameNode), value);
        },
        frameNode, LpxAttribute::LPX_PIXEL_STRETCH_EFFECT, MakeStretchWithSingleLpxEdge);
}

/**
 * @tc.name: ViewAbstractSetterCallbackTest003
 * @tc.desc: SetClipShape and SetMask register the LPX update callback when the width or the height uses LPX
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestSetterCallbackNg, ViewAbstractSetterCallbackTest003, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);
    auto pxShape = AceType::MakeRefPtr<BasicShape>();
    pxShape->SetWidth(PX_DIMEN);
    pxShape->SetHeight(PX_DIMEN);
    auto widthShape = AceType::MakeRefPtr<BasicShape>();
    widthShape->SetWidth(LPX_DIMEN);
    auto heightShape = AceType::MakeRefPtr<BasicShape>();
    heightShape->SetHeight(LPX_DIMEN);

    /**
     * @tc.steps: step1. neither width nor height of the clip shape uses LPX
     * @tc.expected: the attribute of the clip shape is unregistered
     */
    ViewAbstract::SetClipShape(pxShape);
    ViewAbstract::SetClipShape(AceType::RawPtr(frameNode), pxShape);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_CLIP_SHAPE), 0);

    /**
     * @tc.steps: step2. only the width and then only the height of the clip shape uses LPX
     * @tc.expected: the attribute and the update callback of the clip shape are registered
     */
    ViewAbstract::SetClipShape(widthShape);
    ViewAbstract::SetClipShape(AceType::RawPtr(frameNode), widthShape);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_CLIP_SHAPE), 1);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_CLIP_SHAPE), 1);
    ViewAbstract::SetClipShape(heightShape);
    ViewAbstract::SetClipShape(AceType::RawPtr(frameNode), heightShape);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_CLIP_SHAPE), 1);

    /**
     * @tc.steps: step3. the mask is null and then a shape without LPX
     * @tc.expected: the attribute of the mask shape is unregistered
     */
    ViewAbstract::SetMask(nullptr);
    ViewAbstract::SetMask(AceType::RawPtr(frameNode), nullptr);
    ViewAbstract::SetMask(pxShape);
    ViewAbstract::SetMask(AceType::RawPtr(frameNode), pxShape);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_MASK_SHAPE), 0);

    /**
     * @tc.steps: step4. only the width and then only the height of the mask uses LPX
     * @tc.expected: the attribute and the update callback of the mask shape are registered
     */
    ViewAbstract::SetMask(widthShape);
    ViewAbstract::SetMask(AceType::RawPtr(frameNode), widthShape);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_MASK_SHAPE), 1);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_MASK_SHAPE), 1);
    ViewAbstract::SetMask(heightShape);
    ViewAbstract::SetMask(AceType::RawPtr(frameNode), heightShape);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_MASK_SHAPE), 1);
}

/**
 * @tc.name: ViewAbstractSetterCallbackTest004
 * @tc.desc: The dimension variants of the radius, dash gap and dash width setters register the LPX update callback
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestSetterCallbackNg, ViewAbstractSetterCallbackTest004, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step1. the value uses LPX
     * @tc.expected: the attributes and the update callbacks are registered
     */
    ViewAbstract::SetBorderRadius(LPX_DIMEN);
    ViewAbstract::SetBorderRadius(AceType::RawPtr(frameNode), LPX_DIMEN);
    // both variants register the same attribute and update callback on the stack node
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_RADIUS), 1);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_BORDER_RADIUS), 1);
    ViewAbstract::SetDashGap(LPX_DIMEN);
    ViewAbstract::SetDashGap(AceType::RawPtr(frameNode), LPX_DIMEN);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_DASH_GAP), 1);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_BORDER_DASH_GAP), 1);
    ViewAbstract::SetDashWidth(LPX_DIMEN);
    ViewAbstract::SetDashWidth(AceType::RawPtr(frameNode), LPX_DIMEN);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_DASH_WIDTH), 1);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_BORDER_DASH_WIDTH), 1);

    /**
     * @tc.steps: step2. the value uses no LPX
     * @tc.expected: the attributes and the update callbacks are unregistered
     */
    ViewAbstract::SetBorderRadius(PX_DIMEN);
    ViewAbstract::SetBorderRadius(AceType::RawPtr(frameNode), PX_DIMEN);
    ViewAbstract::SetDashGap(PX_DIMEN);
    ViewAbstract::SetDashGap(AceType::RawPtr(frameNode), PX_DIMEN);
    ViewAbstract::SetDashWidth(PX_DIMEN);
    ViewAbstract::SetDashWidth(AceType::RawPtr(frameNode), PX_DIMEN);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_RADIUS), 1);
    EXPECT_EQ(frameNode->lpxUpdateCallbacks_.count(LpxAttribute::LPX_BORDER_RADIUS), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_DASH_GAP), 1);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_BORDER_DASH_WIDTH), 1);
}

/**
 * @tc.name: ViewAbstractSetterCallbackTest005
 * @tc.desc: Setters register their update callback while config change handling is enabled and a color mode change
 *           runs them
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestSetterCallbackNg, ViewAbstractSetterCallbackTest005, TestSize.Level1)
{
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    auto shape = AceType::MakeRefPtr<BasicShape>();
    auto progress = AceType::MakeRefPtr<ProgressMaskProperty>();
    Shadow shadow;
    BorderWidthProperty borderWidth;
    borderWidth.SetBorderWidth(PX_DIMEN);
    BorderRadiusProperty borderRadius;
    borderRadius.SetRadius(PX_DIMEN);
    BorderColorProperty borderColor;
    borderColor.SetColor(Color::BLACK);
    PaddingProperty padding;
    padding.left = CalcLength(PX_DIMEN);
    EdgesParam edges;
    edges.left = Dimension(PX_DIMEN);

    /**
     * @tc.steps: step1. config change handling is enabled and the setters are called for the stack node
     */
    g_isConfigChangePerform = true;
    ViewAbstract::SetClipShape(shape);
    ViewAbstract::SetProgressMask(progress);
    ViewAbstract::SetMask(shape);
    ViewAbstract::SetBackShadow(shadow);
    ViewAbstract::SetShadowShape(shape);
    ViewAbstract::SetClipEdge(true);
    ViewAbstract::SetBorderWidth(borderWidth);
    ViewAbstract::SetBorderColor(borderColor);
    ViewAbstract::SetBorderRadius(borderRadius);
    ViewAbstract::SetDashGap(borderWidth);
    ViewAbstract::SetDashWidth(borderWidth);
    ViewAbstract::SetPadding(padding);
    ViewAbstract::SetMargin(padding);
    ViewAbstract::SetSafeAreaPadding(padding);
    ViewAbstract::SetPositionEdges(edges);
    ViewAbstract::SetOffsetEdges(edges);

    /**
     * @tc.steps: step2. the setters are called for the node directly, a clip shape is already set when the clip
     *           edge is set and a progress mask is already set when the mask is set
     */
    ViewAbstract::SetClipShape(AceType::RawPtr(frameNode), shape);
    ViewAbstract::SetProgressMask(AceType::RawPtr(frameNode), progress);
    ViewAbstract::SetMask(AceType::RawPtr(frameNode), shape);
    ViewAbstract::SetBackShadow(AceType::RawPtr(frameNode), shadow);
    ViewAbstract::SetShadowShape(AceType::RawPtr(frameNode), nullptr);
    ViewAbstract::SetClipEdge(AceType::RawPtr(frameNode), true);
    ViewAbstract::SetBorderWidth(AceType::RawPtr(frameNode), borderWidth);
    ViewAbstract::SetBorderColor(AceType::RawPtr(frameNode), borderColor);
    ViewAbstract::SetBorderRadius(AceType::RawPtr(frameNode), borderRadius);
    ViewAbstract::SetDashGap(AceType::RawPtr(frameNode), borderWidth);
    ViewAbstract::SetDashWidth(AceType::RawPtr(frameNode), borderWidth);
    ViewAbstract::SetPadding(AceType::RawPtr(frameNode), padding);
    ViewAbstract::SetMargin(AceType::RawPtr(frameNode), padding);
    ViewAbstract::SetSafeAreaPadding(AceType::RawPtr(frameNode), padding);
    ViewAbstract::SetPositionEdges(AceType::RawPtr(frameNode), edges);
    ViewAbstract::SetOffsetEdges(AceType::RawPtr(frameNode), edges);

    /**
     * @tc.steps: step3. a color mode change runs the registered update callbacks twice
     * @tc.expected: the callbacks run without a resource manager and with the cached values
     */
    pattern->OnColorModeChange(0);
    pattern->OnColorModeChange(0);
    g_isConfigChangePerform = false;

    /**
     * @tc.steps: step4. one node only registered a mask and another one only registered a progress mask
     * @tc.expected: the callbacks run while the other kind of mask is not set
     */
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto maskNode = FrameNode::CreateFrameNode("maskNode", stack->ClaimNodeId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(maskNode, nullptr);
    auto progressNode = FrameNode::CreateFrameNode(
        "progressNode", stack->ClaimNodeId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(progressNode, nullptr);
    g_isConfigChangePerform = true;
    ViewAbstract::SetMask(AceType::RawPtr(maskNode), shape);
    maskNode->GetPattern<Pattern>()->OnColorModeChange(0);
    ViewAbstract::SetProgressMask(AceType::RawPtr(progressNode), progress);
    progressNode->GetPattern<Pattern>()->OnColorModeChange(0);
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: ViewAbstractSetterCallbackTest006
 * @tc.desc: The padding update callback of a text input node also updates the padding set by the user
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestSetterCallbackNg, ViewAbstractSetterCallbackTest006, TestSize.Level1)
{
    auto* stack = ViewStackProcessor::GetInstance();
    auto textInput = FrameNode::CreateFrameNode(
        V2::TEXTINPUT_ETS_TAG, stack->ClaimNodeId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(textInput, nullptr);
    auto pattern = textInput->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    PaddingProperty padding;
    padding.left = CalcLength(PX_DIMEN);

    /**
     * @tc.steps: step1. config change handling is enabled, the padding is set and a color mode change runs the
     *           update callback
     * @tc.expected: the node has no text field paint property, so only the layout padding is updated
     */
    g_isConfigChangePerform = true;
    ViewAbstract::SetPadding(AceType::RawPtr(textInput), padding);
    pattern->OnColorModeChange(0);
    g_isConfigChangePerform = false;
    EXPECT_NE(textInput->GetLayoutProperty(), nullptr);
}
} // namespace OHOS::Ace::NG
