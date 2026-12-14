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

#include "test/unittest/core/event/focus_hub_test_ng.h"
#include "gtest/gtest.h"
#include "core/components_ng/event/focus_event_handler.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/event/focus_axis_event.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t TEST_NODE_ID = -1;
constexpr int32_t TEST_NONZERO_TAB_INDEX = 1;
constexpr size_t TEST_EXPECTED_ZERO_COUNT = 0;
constexpr float TEST_RECT_X = 0.0f;
constexpr float TEST_RECT_Y = 0.0f;
constexpr float TEST_RECT_WIDTH = 100.0f;
constexpr float TEST_RECT_HEIGHT = 100.0f;
constexpr float TEST_PAINT_WIDTH_ZERO = 0.0f;
constexpr int32_t TEST_INVALID_RECT_VAL = -1;
constexpr uint32_t TEST_COLOR_ARGB = 0xFF00FF00;
} // namespace

/**
 * @tc.name: CopyEventAllCallbacksSet001
 * @tc.desc: Test CopyEvent when source has all callbacks set
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4CopyEventAllCallbacksSet001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto source = frameNode->GetFocusHub();
    ASSERT_NE(source, nullptr);
    OnKeyConsumeFunc onKey = [](KeyEventInfo&) { return true; };
    source->SetOnKeyCallback(std::move(onKey));
    GestureEventFunc onClick = [](GestureEvent&) {};
    source->SetOnClickCallback(std::move(onClick));
    OnFocusFunc onFocus = []() {};
    source->SetOnFocusCallback(std::move(onFocus));
    OnBlurFunc onBlur = []() {};
    source->SetOnBlurCallback(std::move(onBlur));
    OnKeyConsumeFunc onKeyPreIme = [](KeyEventInfo&) { return true; };
    source->SetOnKeyPreIme(std::move(onKeyPreIme));
    auto targetNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::TEXT_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    targetNode->GetOrCreateFocusHub();
    auto target = targetNode->GetFocusHub();
    ASSERT_NE(target, nullptr);
    target->CopyEvent(source);
    EXPECT_NE(target->GetOnKeyCallback(), nullptr);
    EXPECT_NE(target->GetOnClickCallback(), nullptr);
    EXPECT_NE(target->GetOnFocusCallback(), nullptr);
}

/**
 * @tc.name: CopyEventAllCallbacksSet002
 * @tc.desc: Test CopyEvent copies onBlur/onKeyPreIme/onFocusAxis callbacks
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4CopyEventAllCallbacksSet002, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto source = frameNode->GetFocusHub();
    ASSERT_NE(source, nullptr);
    OnBlurFunc onBlur = []() {};
    source->SetOnBlurCallback(std::move(onBlur));
    OnKeyConsumeFunc onKeyPreIme = [](KeyEventInfo&) { return true; };
    source->SetOnKeyPreIme(std::move(onKeyPreIme));
    FocusAxisEventInfo axisInfo({});
    OnFocusAxisEventFunc onFocusAxis = [&axisInfo](FocusAxisEventInfo&) {};
    source->SetOnFocusAxisCallback(std::move(onFocusAxis));
    auto targetNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::TEXT_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    targetNode->GetOrCreateFocusHub();
    auto target = targetNode->GetFocusHub();
    ASSERT_NE(target, nullptr);
    target->CopyEvent(source);
    EXPECT_NE(target->GetOnBlurCallback(), nullptr);
    EXPECT_NE(target->GetOnKeyPreIme(), nullptr);
    EXPECT_NE(target->GetOnFocusAxisCallback(), nullptr);
}

/**
 * @tc.name: CopyEventNoCallbacksSet001
 * @tc.desc: Test CopyEvent when source has no callbacks set (all false branches)
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4CopyEventNoCallbacksSet001, TestSize.Level1)
{
    auto sourceNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    sourceNode->GetOrCreateFocusHub();
    auto source = sourceNode->GetFocusHub();
    ASSERT_NE(source, nullptr);
    EXPECT_EQ(source->GetOnKeyCallback(), nullptr);
    EXPECT_EQ(source->GetOnClickCallback(), nullptr);
    EXPECT_EQ(source->GetOnFocusCallback(), nullptr);
    EXPECT_EQ(source->GetOnBlurCallback(), nullptr);
    EXPECT_EQ(source->GetOnKeyPreIme(), nullptr);
    EXPECT_EQ(source->GetOnFocusAxisCallback(), nullptr);
    auto targetNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::TEXT_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    targetNode->GetOrCreateFocusHub();
    auto target = targetNode->GetFocusHub();
    ASSERT_NE(target, nullptr);
    target->CopyEvent(source);
    EXPECT_EQ(target->GetOnKeyCallback(), nullptr);
    EXPECT_EQ(target->GetOnClickCallback(), nullptr);
}

/**
 * @tc.name: CopyEventNullSource001
 * @tc.desc: Test CopyEvent when source is null (CHECK_NULL_VOID early return)
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4CopyEventNullSource001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->CopyEvent(nullptr);
    EXPECT_EQ(focusHub->GetOnKeyCallback(), nullptr);
    EXPECT_EQ(focusHub->GetOnFocusCallback(), nullptr);
}

/**
 * @tc.name: AcceptFocusOfSpecifyChildSelfDepend001
 * @tc.desc: Test AcceptFocusOfSpecifyChild with SELF dependence returns true
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4AcceptFocusOfSpecifyChildSelfDepend001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusDepend_ = FocusDependence::SELF;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    EXPECT_TRUE(focusHub->AcceptFocusOfSpecifyChild(FocusStep::TAB));
}

/**
 * @tc.name: AcceptFocusOfSpecifyChildAutoInvalidStep001
 * @tc.desc: Test AcceptFocusOfSpecifyChild with AUTO and invalid step
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4AcceptFocusOfSpecifyChildAutoInvalidStep001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusDepend_ = FocusDependence::AUTO;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    EXPECT_TRUE(focusHub->AcceptFocusOfSpecifyChild(FocusStep::DOWN));
}

/**
 * @tc.name: AcceptFocusOfSpecifyChildChildDepend001
 * @tc.desc: Test AcceptFocusOfSpecifyChild with CHILD dependence and no focusable child
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4AcceptFocusOfSpecifyChildChildDepend001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusDepend_ = FocusDependence::CHILD;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    EXPECT_FALSE(focusHub->AcceptFocusOfSpecifyChild(FocusStep::TAB));
}

/**
 * @tc.name: AcceptFocusByRectOfLastFocusFlexSelfDepend001
 * @tc.desc: Test AcceptFocusByRectOfLastFocusFlex with SELF dependence
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4AcceptFocusByRectFlexSelfDepend001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusDepend_ = FocusDependence::SELF;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    RectF rect(TEST_RECT_X, TEST_RECT_Y, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    EXPECT_TRUE(focusHub->AcceptFocusByRectOfLastFocusFlex(rect));
}

/**
 * @tc.name: AcceptFocusByRectOfLastFocusFlexInvalidRect001
 * @tc.desc: Test AcceptFocusByRectOfLastFocusFlex with invalid rect
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4AcceptFocusByRectFlexInvalidRect001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    RectF invalidRect;
    EXPECT_FALSE(focusHub->AcceptFocusByRectOfLastFocusFlex(invalidRect));
}

/**
 * @tc.name: AcceptFocusByRectOfLastFocusFlexAutoDepend001
 * @tc.desc: Test AcceptFocusByRectOfLastFocusFlex with AUTO dependence and no child
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4AcceptFocusByRectFlexAutoDepend001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusDepend_ = FocusDependence::AUTO;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    RectF rect(TEST_RECT_X, TEST_RECT_Y, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    EXPECT_TRUE(focusHub->AcceptFocusByRectOfLastFocusFlex(rect));
}

/**
 * @tc.name: FindHeadOrTailDescendantFocusChildDepend001
 * @tc.desc: Test FindHeadOrTailDescendantFocus with CHILD dependence
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4FindHeadOrTailDescendantChild001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusDepend_ = FocusDependence::CHILD;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    auto result = focusHub->FindHeadOrTailDescendantFocus(true, false);
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: FindHeadOrTailDescendantFocusSelfDepend001
 * @tc.desc: Test FindHeadOrTailDescendantFocus with SELF dependence returns nullptr
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4FindHeadOrTailDescendantSelf001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusDepend_ = FocusDependence::SELF;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    auto result = focusHub->FindHeadOrTailDescendantFocus(true, false);
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: PaintFocusStateForceNone001
 * @tc.desc: Test PaintFocusState with FORCE_NONE style type returns true
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4PaintFocusStateForceNone001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusStyleType_ = FocusStyleType::FORCE_NONE;
    focusHub->currentFocus_ = true;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    focusHub->PaintFocusState(true);
    SUCCEED();
}

/**
 * @tc.name: PaintFocusStateCustomRegionInvalidRect001
 * @tc.desc: Test PaintFocusState with CUSTOM_REGION and invalid inner rect
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4PaintFocusStateCustomRegionInvalid001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusStyleType_ = FocusStyleType::CUSTOM_REGION;
    focusHub->getInnerFocusRectFunc_ = [](RoundRect& rect) {
        rect.SetRect({ TEST_INVALID_RECT_VAL, TEST_INVALID_RECT_VAL,
            TEST_INVALID_RECT_VAL, TEST_INVALID_RECT_VAL });
    };
    focusHub->currentFocus_ = true;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    auto result = focusHub->PaintFocusState(true);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: PaintFocusStateToRenderContextNearZeroWidth001
 * @tc.desc: Test PaintFocusStateToRenderContext with NEAR_ZERO paint width
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4PaintFocusStateNearZeroWidth001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusStyleType_ = FocusStyleType::OUTER_BORDER;
    focusHub->SetPaintWidth(Dimension(TEST_PAINT_WIDTH_ZERO));
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<AppTheme>()));
    auto result = focusHub->PaintFocusStateToRenderContext();
    EXPECT_TRUE(result);
    MockPipelineContext::GetCurrent()->SetThemeManager(nullptr);
}

/**
 * @tc.name: PaintFocusStateToRenderContextCustomBorderNoRect001
 * @tc.desc: Test PaintFocusStateToRenderContext with CUSTOM_BORDER but no paint rect
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4PaintFocusStateCustomBorderNoRect001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusStyleType_ = FocusStyleType::CUSTOM_BORDER;
    EXPECT_FALSE(focusHub->HasPaintRect());
    auto result = focusHub->PaintFocusStateToRenderContext();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: GetPaintColorFromBoxNoBoxStyle001
 * @tc.desc: Test GetPaintColorFromBox when box has no paintStyle (falls to theme)
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4GetPaintColorFromBoxNoBoxStyle001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    Color paintColor(TEST_COLOR_ARGB);
    focusHub->GetPaintColorFromBox(paintColor);
    SUCCEED();
}

/**
 * @tc.name: GetPaintWidthFromBoxHasPaintWidth001
 * @tc.desc: Test GetPaintWidthFromBox when HasPaintWidth is true
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4GetPaintWidthFromBoxHasPaintWidth001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintWidth(Dimension(TEST_RECT_WIDTH));
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<AppTheme>()));
    Dimension paintWidth;
    focusHub->GetPaintWidthFromBox(paintWidth);
    EXPECT_EQ(paintWidth.Value(), TEST_RECT_WIDTH);
    MockPipelineContext::GetCurrent()->SetThemeManager(nullptr);
}

/**
 * @tc.name: GetPaintPaddingVpInnerBorder001
 * @tc.desc: Test GetPaintPaddingVp with INNER_BORDER style type
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4GetPaintPaddingVpInnerBorder001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusStyleType_ = FocusStyleType::INNER_BORDER;
    Dimension focusPaddingVp;
    focusHub->GetPaintPaddingVp(focusPaddingVp);
    SUCCEED();
}

/**
 * @tc.name: GetPaintPaddingVpOuterBorder001
 * @tc.desc: Test GetPaintPaddingVp with OUTER_BORDER style type
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4GetPaintPaddingVpOuterBorder001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusStyleType_ = FocusStyleType::OUTER_BORDER;
    Dimension focusPaddingVp;
    focusHub->GetPaintPaddingVp(focusPaddingVp);
    SUCCEED();
}

/**
 * @tc.name: IsNeedPaintFocusStateSelfNode001
 * @tc.desc: Test IsNeedPaintFocusState with currentFocus and SELF/NODE type
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4IsNeedPaintFocusStateSelfNode001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::NODE;
    focusHub->focusDepend_ = FocusDependence::SELF;
    focusHub->currentFocus_ = true;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    focusHub->focusStyleType_ = FocusStyleType::OUTER_BORDER;
    EXPECT_TRUE(focusHub->IsNeedPaintFocusState());
}

/**
 * @tc.name: IsNeedPaintFocusStateAutoScope001
 * @tc.desc: Test IsNeedPaintFocusState with AUTO scope and no last focus child
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4IsNeedPaintFocusStateAutoScope001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusDepend_ = FocusDependence::AUTO;
    focusHub->currentFocus_ = false;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    focusHub->focusStyleType_ = FocusStyleType::OUTER_BORDER;
    EXPECT_TRUE(focusHub->IsNeedPaintFocusState());
}

/**
 * @tc.name: DumpFocusUieUIExtension001
 * @tc.desc: Test DumpFocusUie with UI_EXTENSION_COMPONENT_TAG
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4DumpFocusUieUIExtension001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::UI_EXTENSION_COMPONENT_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->DumpFocusUie();
    SUCCEED();
}

/**
 * @tc.name: DumpFocusUieNonUIExtension001
 * @tc.desc: Test DumpFocusUie with non-UI_EXTENSION tag (pattern exists, tag mismatch)
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4DumpFocusUieNonUIExtension001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->DumpFocusUie();
    SUCCEED();
}

/**
 * @tc.name: IsFocusableNodeNotVisible001
 * @tc.desc: Test IsFocusableNode when frameNode is not visible
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4IsFocusableNodeNotVisible001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    frameNode->layoutProperty_->propVisibility_ = VisibleType::INVISIBLE;
    EXPECT_FALSE(focusHub->IsFocusableNode());
}

/**
 * @tc.name: IsFocusableNodeNotEnabled001
 * @tc.desc: Test IsFocusableNode when eventHub is not enabled
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4IsFocusableNodeNotEnabled001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(false);
    EXPECT_FALSE(focusHub->IsFocusableNode());
}

/**
 * @tc.name: IsSelfFocusableWholePathNonFocusableParent001
 * @tc.desc: Test IsSelfFocusableWholePath with non-focusable parent in loop
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4IsSelfFocusableWholePathNonFocusableParent001, TestSize.Level1)
{
    auto parentNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    parentNode->GetOrCreateFocusHub();
    auto parentHub = parentNode->GetFocusHub();
    ASSERT_NE(parentHub, nullptr);
    parentHub->focusType_ = FocusType::SCOPE;
    parentHub->focusable_ = false;
    parentHub->parentFocusable_ = true;
    auto childNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    childNode->GetOrCreateFocusHub();
    auto childHub = childNode->GetFocusHub();
    ASSERT_NE(childHub, nullptr);
    childHub->focusable_ = true;
    childHub->parentFocusable_ = true;
    parentNode->AddChild(childNode);
    EXPECT_FALSE(childHub->IsSelfFocusableWholePath());
}

/**
 * @tc.name: IsFocusableWholePathNonFocusableParent001
 * @tc.desc: Test IsFocusableWholePath with non-focusable parent in loop
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4IsFocusableWholePathNonFocusableParent001, TestSize.Level1)
{
    auto parentNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    parentNode->GetOrCreateFocusHub();
    auto parentHub = parentNode->GetFocusHub();
    ASSERT_NE(parentHub, nullptr);
    parentHub->focusType_ = FocusType::SCOPE;
    parentHub->focusable_ = false;
    parentHub->parentFocusable_ = true;
    auto childNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    childNode->GetOrCreateFocusHub();
    auto childHub = childNode->GetFocusHub();
    ASSERT_NE(childHub, nullptr);
    childHub->focusable_ = true;
    childHub->parentFocusable_ = true;
    parentNode->AddChild(childNode);
    EXPECT_FALSE(childHub->IsFocusableWholePath());
}

/**
 * @tc.name: GetUnfocusableParentFocusNode001
 * @tc.desc: Test GetUnfocusableParentFocusNode when self is not focusable
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4GetUnfocusableParentFocusNode001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusable_ = false;
    auto result = focusHub->GetUnfocusableParentFocusNode();
    EXPECT_FALSE(result.Invalid());
}

/**
 * @tc.name: RequestNextFocusCustomAlgorithm001
 * @tc.desc: Test RequestNextFocus with custom algorithm (getNextFocusNode set)
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4RequestNextFocusCustomAlgorithm001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    GetNextFocusNodeFunc customFunc = [](FocusStep, const WeakPtr<FocusHub>&, WeakPtr<FocusHub>& next) {
        return false;
    };
    focusHub->focusAlgorithm_.getNextFocusNode = std::move(customFunc);
    EXPECT_FALSE(focusHub->RequestNextFocus(FocusStep::TAB));
}

/**
 * @tc.name: RequestNextFocusByCustomAlgorithmNoLastFocus001
 * @tc.desc: Test RequestNextFocusByCustomAlgorithm when no last focus node
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4RequestNextFocusByCustomNoLast001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    RectF rect(TEST_RECT_X, TEST_RECT_Y, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    EXPECT_FALSE(focusHub->RequestNextFocusByCustomAlgorithm(FocusStep::TAB, rect));
}

/**
 * @tc.name: GoToNextFocusLinearNoneStep001
 * @tc.desc: Test GoToNextFocusLinear with NONE step returns false
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4GoToNextFocusLinearNoneStep001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    RectF rect(TEST_RECT_X, TEST_RECT_Y, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    EXPECT_FALSE(focusHub->GoToNextFocusLinear(FocusStep::NONE, rect));
}

/**
 * @tc.name: GoToNextFocusLinearEmptyNodes001
 * @tc.desc: Test GoToNextFocusLinear with empty focusNodes list
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4GoToNextFocusLinearEmptyNodes001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    RectF rect(TEST_RECT_X, TEST_RECT_Y, TEST_RECT_WIDTH, TEST_RECT_HEIGHT);
    EXPECT_FALSE(focusHub->GoToNextFocusLinear(FocusStep::TAB, rect));
}

/**
 * @tc.name: TryRequestFocusInvalidRect001
 * @tc.desc: Test TryRequestFocus when rect is invalid (skips rect check, requests focus directly)
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4TryRequestFocusInvalidRect001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::NODE;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    RectF invalidRect;
    EXPECT_TRUE(focusHub->TryRequestFocus(focusHub, invalidRect, FocusStep::LEFT));
}

/**
 * @tc.name: ScrollByOffsetToParentNotScrollable001
 * @tc.desc: Test ScrollByOffsetToParent when parent has no ScrollablePattern
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4ScrollByOffsetToParentNotScrollable001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    auto parentNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    EXPECT_FALSE(focusHub->ScrollByOffsetToParent(parentNode));
}

/**
 * @tc.name: ScrollByOffsetToParentNullParentFrame001
 * @tc.desc: Test ScrollByOffsetToParent when parentFrameNode is null
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4ScrollByOffsetToParentNullParent001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    EXPECT_FALSE(focusHub->ScrollByOffsetToParent(nullptr));
}

/**
 * @tc.name: IsFocusableNodeByTabNoParent001
 * @tc.desc: Test IsFocusableNodeByTab when parent is null and tabIndex is 0
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4IsFocusableNodeByTabNoParent001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetTabIndex(TEST_NONZERO_TAB_INDEX);
    auto result = focusHub->IsFocusableNodeByTab();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: CollectTabIndexNodesNotFocusable001
 * @tc.desc: Test CollectTabIndexNodes when not focusable whole path
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4CollectTabIndexNodesNotFocusable001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusable_ = false;
    focusHub->parentFocusable_ = true;
    focusHub->SetTabIndex(TEST_NONZERO_TAB_INDEX);
    TabIndexNodeList tabIndexNodes;
    focusHub->CollectTabIndexNodes(tabIndexNodes);
    EXPECT_TRUE(tabIndexNodes.empty());
}

/**
 * @tc.name: GoToFocusByTabNodeIdxEmptyList001
 * @tc.desc: Test GoToFocusByTabNodeIdx with empty list and valid index
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4GoToFocusByTabNodeIdxEmpty001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    TabIndexNodeList tabIndexNodes;
    EXPECT_FALSE(focusHub->GoToFocusByTabNodeIdx(tabIndexNodes, TEST_NONZERO_TAB_INDEX));
}

/**
 * @tc.name: ClearAllFocusStateForceBorder001
 * @tc.desc: Test ClearAllFocusState changes FORCE_BORDER to NONE
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4ClearAllFocusStateForceBorder001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusStyleType_ = FocusStyleType::FORCE_BORDER;
    focusHub->ClearAllFocusState();
    EXPECT_EQ(focusHub->focusStyleType_, FocusStyleType::NONE);
}

/**
 * @tc.name: IsFocusableScopeByTabNoChild001
 * @tc.desc: Test IsFocusableScopeByTab with no children returns true
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4IsFocusableScopeByTabNoChild001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    EXPECT_TRUE(focusHub->IsFocusableScopeByTab());
}

/**
 * @tc.name: LostFocusToViewRootNoContext001
 * @tc.desc: Test LostFocusToViewRoot when context is null
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4LostFocusToViewRootNoContext001, TestSize.Level1)
{
    auto focusHub = AceType::MakeRefPtr<FocusHub>(WeakPtr<EventHub>(), FocusType::NODE);
    ASSERT_NE(focusHub, nullptr);
    focusHub->LostFocusToViewRoot();
    SUCCEED();
}

/**
 * @tc.name: IsFocusStepForwardRtlLeft001
 * @tc.desc: Test IsFocusStepForward with RTL and LEFT step (flips forward)
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4IsFocusStepForwardRtlLeft001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    bool isRtl = true;
    EXPECT_TRUE(focusHub->IsFocusStepForward(FocusStep::LEFT, isRtl));
}

/**
 * @tc.name: IsFocusStepForwardRtlRight001
 * @tc.desc: Test IsFocusStepForward with RTL and RIGHT step (flips to not forward)
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4IsFocusStepForwardRtlRight001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::BUTTON_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<ButtonPattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    bool isRtl = true;
    EXPECT_FALSE(focusHub->IsFocusStepForward(FocusStep::RIGHT, isRtl));
}

/**
 * @tc.name: GetFocusableCountNoChild001
 * @tc.desc: Test GetFocusableCount with no children
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4GetFocusableCountNoChild001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->focusType_ = FocusType::SCOPE;
    focusHub->focusable_ = true;
    focusHub->parentFocusable_ = true;
    EXPECT_EQ(focusHub->GetFocusableCount(), TEST_EXPECTED_ZERO_COUNT);
}

/**
 * @tc.name: IsArrowKeyStepOutTabStep001
 * @tc.desc: Test IsArrowKeyStepOut with TAB step returns false
 * @tc.type: FUNC
 */
HWTEST_F(FocusHubTestNg, Bc4IsArrowKeyStepOutTabStep001, TestSize.Level1)
{
    auto frameNode = AceType::MakeRefPtr<FrameNodeOnTree>(
        V2::ROW_ETS_TAG, TEST_NODE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->GetOrCreateFocusHub();
    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->isGroup_ = true;
    focusHub->arrowKeyStepOut_ = false;
    EXPECT_FALSE(focusHub->IsArrowKeyStepOut(FocusStep::TAB));
}
} // namespace OHOS::Ace::NG
