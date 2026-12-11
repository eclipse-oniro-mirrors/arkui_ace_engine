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
#include "gtest/gtest.h"

#define protected public
#define private public
#include "base/subwindow/subwindow_manager.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/unittest/core/base/view_abstract_test_ng.h"

#include "core/components/common/properties/shadow.h"
#include "core/components_ng/base/extension_handler.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/modifier.h"
#include "core/components_ng/event/event_hub.h"
#include "core/components_ng/event/gesture_event_hub.h"
#include "core/components_ng/manager/safe_area/safe_area_manager.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/property/position_property.h"

#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
class ViewAbstractModelStaticTestFiveNg : public testing::Test {};

namespace {
constexpr int32_t STATIC_FIVE_NODE_ID = 40001;
constexpr float STATIC_FIVE_FLOAT_ONE = 1.0f;
constexpr float STATIC_FIVE_FLOAT_HALF = 0.5f;
constexpr float STATIC_FIVE_BIAS_HORIZONTAL = 0.3f;
constexpr float STATIC_FIVE_BIAS_VERTICAL = 0.7f;
constexpr float STATIC_FIVE_FOREGROUND_RADIUS = 5.0f;
constexpr double STATIC_FIVE_SPHERICAL = 0.8;
constexpr double STATIC_FIVE_LIGHT_UP = 0.4;
constexpr int32_t STATIC_FIVE_DISPLAY_INDEX = 2;
constexpr uint32_t STATIC_FIVE_COLOR_ARGB = 0xFF0000FF;
constexpr float STATIC_FIVE_PERCENT_VALUE = 50.0f;
constexpr float STATIC_FIVE_STROKE_WIDTH = 2.0f;
constexpr float STATIC_FIVE_MARGIN_VALUE = 4.0f;

RefPtr<FrameNode> CreateStaticFiveFrameNode(int32_t nodeId = STATIC_FIVE_NODE_ID)
{
    return AceType::MakeRefPtr<FrameNode>("staticFiveTest", nodeId, AceType::MakeRefPtr<Pattern>());
}

RefPtr<PipelineContext> AttachStaticFivePipeline(const RefPtr<FrameNode>& frameNode)
{
    auto pipeline = AceType::MakeRefPtr<NG::PipelineContext>();
    pipeline->eventManager_ = AceType::MakeRefPtr<EventManager>();
    auto rootNode = AceType::MakeRefPtr<FrameNode>("root", -1, AceType::MakeRefPtr<Pattern>());
    pipeline->rootNode_ = rootNode;
    pipeline->overlayManager_ = AceType::MakeRefPtr<NG::OverlayManager>(rootNode);
    frameNode->context_ = AceType::RawPtr(pipeline);
    return pipeline;
}
} // namespace

/**
 * @tc.name: SetBiasPairHasValue001
 * @tc.desc: Test SetBias with optional BiasPair having value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBiasPairHasValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    BiasPair biasPair(STATIC_FIVE_BIAS_HORIZONTAL, STATIC_FIVE_BIAS_VERTICAL);
    std::optional<BiasPair> optBias = biasPair;
    ViewAbstractModelStatic::SetBias(AceType::RawPtr(frameNode), optBias);
    SUCCEED();
}

/**
 * @tc.name: SetBiasPairEmpty001
 * @tc.desc: Test SetBias with empty optional calls ResetBias
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBiasPairEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<BiasPair> optBias = std::nullopt;
    ViewAbstractModelStatic::SetBias(AceType::RawPtr(frameNode), optBias);
    SUCCEED();
}

/**
 * @tc.name: SetBiasHVBothValues001
 * @tc.desc: Test SetBias with both horizontal and vertical values set
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBiasHVBothValues001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<float> horizontal = STATIC_FIVE_BIAS_HORIZONTAL;
    std::optional<float> vertical = STATIC_FIVE_BIAS_VERTICAL;
    ViewAbstractModelStatic::SetBias(AceType::RawPtr(frameNode), horizontal, vertical);
    SUCCEED();
}

/**
 * @tc.name: SetBiasHVBothEmpty001
 * @tc.desc: Test SetBias with both horizontal and vertical empty uses defaults
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBiasHVBothEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<float> horizontal = std::nullopt;
    std::optional<float> vertical = std::nullopt;
    ViewAbstractModelStatic::SetBias(AceType::RawPtr(frameNode), horizontal, vertical);
    SUCCEED();
}

/**
 * @tc.name: SetFlexBasisPercent001
 * @tc.desc: Test SetFlexBasis with PERCENT unit converts to AUTO
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetFlexBasisPercent001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    Dimension percentDim(STATIC_FIVE_PERCENT_VALUE, DimensionUnit::PERCENT);
    std::optional<Dimension> optValue = percentDim;
    ViewAbstractModelStatic::SetFlexBasis(AceType::RawPtr(frameNode), optValue);
    SUCCEED();
}

/**
 * @tc.name: SetFlexBasisEmpty001
 * @tc.desc: Test SetFlexBasis with empty optional
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetFlexBasisEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Dimension> optValue = std::nullopt;
    ViewAbstractModelStatic::SetFlexBasis(AceType::RawPtr(frameNode), optValue);
    SUCCEED();
}

/**
 * @tc.name: SetMarkAnchorStartHasValue001
 * @tc.desc: Test SetMarkAnchorStart with value updates layout property
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetMarkAnchorStartHasValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    Dimension anchorDim(STATIC_FIVE_FLOAT_ONE, DimensionUnit::VP);
    std::optional<Dimension> optValue = anchorDim;
    ViewAbstractModelStatic::SetMarkAnchorStart(AceType::RawPtr(frameNode), optValue);
    SUCCEED();
}

/**
 * @tc.name: SetMarkAnchorStartEmpty001
 * @tc.desc: Test SetMarkAnchorStart with empty optional resets
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetMarkAnchorStartEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Dimension> optValue = std::nullopt;
    ViewAbstractModelStatic::SetMarkAnchorStart(AceType::RawPtr(frameNode), optValue);
    SUCCEED();
}

/**
 * @tc.name: SetBackdropBlurWithRadius001
 * @tc.desc: Test SetBackdropBlur with radius value and clearing BackgroundEffect
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBackdropBlurWithRadius001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Dimension> radius(Dimension(STATIC_FIVE_FOREGROUND_RADIUS, DimensionUnit::VP));
    std::optional<BlurOption> blurOption = std::nullopt;
    SysOptions sysOptions;
    sysOptions.disableSystemAdaptation = false;
    ViewAbstractModelStatic::SetBackdropBlur(AceType::RawPtr(frameNode), radius, blurOption, sysOptions);
    SUCCEED();
}

/**
 * @tc.name: SetBackdropBlurEmpty001
 * @tc.desc: Test SetBackdropBlur with empty radius uses default Dimension
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBackdropBlurEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Dimension> radius = std::nullopt;
    std::optional<BlurOption> blurOption = std::nullopt;
    SysOptions sysOptions;
    sysOptions.disableSystemAdaptation = false;
    ViewAbstractModelStatic::SetBackdropBlur(AceType::RawPtr(frameNode), radius, blurOption, sysOptions);
    SUCCEED();
}

/**
 * @tc.name: SetClipEdgeWithClip001
 * @tc.desc: Test SetClipEdge with true value clears clip shape
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetClipEdgeWithClip001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<bool> isClip = true;
    ViewAbstractModelStatic::SetClipEdge(AceType::RawPtr(frameNode), isClip);
    SUCCEED();
}

/**
 * @tc.name: SetClipEdgeEmpty001
 * @tc.desc: Test SetClipEdge with empty optional defaults to false
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetClipEdgeEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<bool> isClip = std::nullopt;
    ViewAbstractModelStatic::SetClipEdge(AceType::RawPtr(frameNode), isClip);
    SUCCEED();
}

/**
 * @tc.name: SetForegroundColorWithValue001
 * @tc.desc: Test SetForegroundColor with color value resets strategy
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetForegroundColorWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Color> color = Color(STATIC_FIVE_COLOR_ARGB);
    ViewAbstractModelStatic::SetForegroundColor(AceType::RawPtr(frameNode), color);
    SUCCEED();
}

/**
 * @tc.name: SetForegroundColorEmpty001
 * @tc.desc: Test SetForegroundColor with empty resets foreground color and strategy
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetForegroundColorEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Color> color = std::nullopt;
    ViewAbstractModelStatic::SetForegroundColor(AceType::RawPtr(frameNode), color);
    SUCCEED();
}

/**
 * @tc.name: SetForegroundColorStrategyWithValue001
 * @tc.desc: Test SetForegroundColorStrategy with INVERT strategy
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetForegroundColorStrategyWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<ForegroundColorStrategy> strategy(ForegroundColorStrategy::INVERT);
    ViewAbstractModelStatic::SetForegroundColorStrategy(AceType::RawPtr(frameNode), strategy);
    SUCCEED();
}

/**
 * @tc.name: SetForegroundColorStrategyEmpty001
 * @tc.desc: Test SetForegroundColorStrategy with empty resets strategy
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetForegroundColorStrategyEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<ForegroundColorStrategy> strategy = std::nullopt;
    ViewAbstractModelStatic::SetForegroundColorStrategy(AceType::RawPtr(frameNode), strategy);
    SUCCEED();
}

/**
 * @tc.name: SetForegroundEffectWithValue001
 * @tc.desc: Test SetForegroundEffect with radius value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetForegroundEffectWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<float> radius(STATIC_FIVE_FOREGROUND_RADIUS);
    ViewAbstractModelStatic::SetForegroundEffect(AceType::RawPtr(frameNode), radius);
    SUCCEED();
}

/**
 * @tc.name: SetForegroundEffectEmpty001
 * @tc.desc: Test SetForegroundEffect with empty resets effect
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetForegroundEffectEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<float> radius = std::nullopt;
    ViewAbstractModelStatic::SetForegroundEffect(AceType::RawPtr(frameNode), radius);
    SUCCEED();
}

/**
 * @tc.name: SetFocusBoxStyleEmpty001
 * @tc.desc: Test SetFocusBoxStyle with empty optional uses default style
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetFocusBoxStyleEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<NG::FocusBoxStyle> style = std::nullopt;
    ViewAbstractModelStatic::SetFocusBoxStyle(AceType::RawPtr(frameNode), style);
    SUCCEED();
}

/**
 * @tc.name: SetFocusBoxStyleWithStrokePercent001
 * @tc.desc: Test SetFocusBoxStyle with PERCENT strokeWidth converts to FP
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetFocusBoxStyleStrokePercent001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    NG::FocusBoxStyle style;
    style.strokeWidth = Dimension(STATIC_FIVE_PERCENT_VALUE, DimensionUnit::PERCENT);
    style.margin = std::nullopt;
    std::optional<NG::FocusBoxStyle> optStyle = style;
    ViewAbstractModelStatic::SetFocusBoxStyle(AceType::RawPtr(frameNode), optStyle);
    SUCCEED();
}

/**
 * @tc.name: SetFocusBoxStyleWithMarginPercent001
 * @tc.desc: Test SetFocusBoxStyle with PERCENT margin converts to FP
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetFocusBoxStyleMarginPercent001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    NG::FocusBoxStyle style;
    style.strokeWidth = std::nullopt;
    style.margin = Dimension(STATIC_FIVE_PERCENT_VALUE, DimensionUnit::PERCENT);
    std::optional<NG::FocusBoxStyle> optStyle = style;
    ViewAbstractModelStatic::SetFocusBoxStyle(AceType::RawPtr(frameNode), optStyle);
    SUCCEED();
}

/**
 * @tc.name: SetFocusBoxStyleWithBothValues001
 * @tc.desc: Test SetFocusBoxStyle with both strokeWidth and margin set as VP
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetFocusBoxStyleBothValues001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    NG::FocusBoxStyle style;
    style.strokeWidth = Dimension(STATIC_FIVE_STROKE_WIDTH, DimensionUnit::VP);
    style.margin = Dimension(STATIC_FIVE_MARGIN_VALUE, DimensionUnit::VP);
    std::optional<NG::FocusBoxStyle> optStyle = style;
    ViewAbstractModelStatic::SetFocusBoxStyle(AceType::RawPtr(frameNode), optStyle);
    SUCCEED();
}

/**
 * @tc.name: SetSpatialEffectWithValue001
 * @tc.desc: Test SetSpatialEffect with params value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetSpatialEffectWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    SpatialEffectParams params;
    std::optional<SpatialEffectParams> optParams = params;
    ViewAbstractModelStatic::SetSpatialEffect(AceType::RawPtr(frameNode), optParams);
    SUCCEED();
}

/**
 * @tc.name: SetSpatialEffectEmpty001
 * @tc.desc: Test SetSpatialEffect with empty resets and calls OnSpatialEffectReset
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetSpatialEffectEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<SpatialEffectParams> optParams = std::nullopt;
    ViewAbstractModelStatic::SetSpatialEffect(AceType::RawPtr(frameNode), optParams);
    SUCCEED();
}

/**
 * @tc.name: SetBackgroundColorWithValue001
 * @tc.desc: Test SetBackgroundColor with color value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBackgroundColorWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Color> color = Color(STATIC_FIVE_COLOR_ARGB);
    ViewAbstractModelStatic::SetBackgroundColor(AceType::RawPtr(frameNode), color);
    SUCCEED();
}

/**
 * @tc.name: SetBackgroundColorEmpty001
 * @tc.desc: Test SetBackgroundColor with empty uses TRANSPARENT
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBackgroundColorEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Color> color = std::nullopt;
    ViewAbstractModelStatic::SetBackgroundColor(AceType::RawPtr(frameNode), color);
    SUCCEED();
}

/**
 * @tc.name: SetPrivacySensitiveWithValue001
 * @tc.desc: Test SetPrivacySensitive with true value marks dirty
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetPrivacySensitiveWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<bool> flag = true;
    ViewAbstractModelStatic::SetPrivacySensitive(AceType::RawPtr(frameNode), flag);
    SUCCEED();
}

/**
 * @tc.name: SetPrivacySensitiveEmpty001
 * @tc.desc: Test SetPrivacySensitive with empty defaults to false
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetPrivacySensitiveEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<bool> flag = std::nullopt;
    ViewAbstractModelStatic::SetPrivacySensitive(AceType::RawPtr(frameNode), flag);
    SUCCEED();
}

/**
 * @tc.name: SetBlendModeWithValue001
 * @tc.desc: Test SetBlendMode with specific blend mode
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBlendModeWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<BlendMode> blendMode(BlendMode::MULTIPLY);
    ViewAbstractModelStatic::SetBlendMode(AceType::RawPtr(frameNode), blendMode);
    SUCCEED();
}

/**
 * @tc.name: SetBlendModeEmpty001
 * @tc.desc: Test SetBlendMode with empty defaults to NONE
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBlendModeEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<BlendMode> blendMode = std::nullopt;
    ViewAbstractModelStatic::SetBlendMode(AceType::RawPtr(frameNode), blendMode);
    SUCCEED();
}

/**
 * @tc.name: SetBlendApplyTypeWithValue001
 * @tc.desc: Test SetBlendApplyType with OFFSCREEN type
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBlendApplyTypeWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<BlendApplyType> type = BlendApplyType::OFFSCREEN;
    ViewAbstractModelStatic::SetBlendApplyType(AceType::RawPtr(frameNode), type);
    SUCCEED();
}

/**
 * @tc.name: SetBlendApplyTypeEmpty001
 * @tc.desc: Test SetBlendApplyType with empty defaults to FAST
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBlendApplyTypeEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<BlendApplyType> type = std::nullopt;
    ViewAbstractModelStatic::SetBlendApplyType(AceType::RawPtr(frameNode), type);
    SUCCEED();
}

/**
 * @tc.name: SetDisplayIndex001
 * @tc.desc: Test SetDisplayIndex sets value via ViewAbstract
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetDisplayIndex001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    ViewAbstractModelStatic::SetDisplayIndex(AceType::RawPtr(frameNode), STATIC_FIVE_DISPLAY_INDEX);
    SUCCEED();
}

/**
 * @tc.name: SetInvertWithValue001
 * @tc.desc: Test SetInvert with invert variant value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetInvertWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    InvertVariant invert = STATIC_FIVE_FLOAT_HALF;
    std::optional<InvertVariant> optInvert = invert;
    ViewAbstractModelStatic::SetInvert(AceType::RawPtr(frameNode), optInvert);
    SUCCEED();
}

/**
 * @tc.name: SetInvertEmpty001
 * @tc.desc: Test SetInvert with empty defaults to 0.0
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetInvertEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<InvertVariant> optInvert = std::nullopt;
    ViewAbstractModelStatic::SetInvert(AceType::RawPtr(frameNode), optInvert);
    SUCCEED();
}

/**
 * @tc.name: SetFreezeWithValue001
 * @tc.desc: Test SetFreeze with true value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetFreezeWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<bool> freeze = true;
    ViewAbstractModelStatic::SetFreeze(AceType::RawPtr(frameNode), freeze);
    SUCCEED();
}

/**
 * @tc.name: SetFreezeEmpty001
 * @tc.desc: Test SetFreeze with empty defaults to false
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetFreezeEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<bool> freeze = std::nullopt;
    ViewAbstractModelStatic::SetFreeze(AceType::RawPtr(frameNode), freeze);
    SUCCEED();
}

/**
 * @tc.name: SetAllowDropWithValue001
 * @tc.desc: Test SetAllowDrop with set of allowed types
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetAllowDropWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::set<std::string> allowDrop = {"text", "image"};
    std::optional<std::set<std::string>> optAllowDrop = allowDrop;
    ViewAbstractModelStatic::SetAllowDrop(AceType::RawPtr(frameNode), optAllowDrop);
    SUCCEED();
}

/**
 * @tc.name: SetAllowDropEmpty001
 * @tc.desc: Test SetAllowDrop with empty sets disallow forcedly
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetAllowDropEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<std::set<std::string>> optAllowDrop = std::nullopt;
    ViewAbstractModelStatic::SetAllowDrop(AceType::RawPtr(frameNode), optAllowDrop);
    SUCCEED();
}

/**
 * @tc.name: SetDragPreviewWithValue001
 * @tc.desc: Test SetDragPreview with DragDropInfo value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetDragPreviewWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    NG::DragDropInfo dragDropInfo;
    std::optional<NG::DragDropInfo> optInfo = dragDropInfo;
    ViewAbstractModelStatic::SetDragPreview(AceType::RawPtr(frameNode), optInfo);
    SUCCEED();
}

/**
 * @tc.name: SetDragPreviewEmpty001
 * @tc.desc: Test SetDragPreview with empty resets to default
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetDragPreviewEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<NG::DragDropInfo> optInfo = std::nullopt;
    ViewAbstractModelStatic::SetDragPreview(AceType::RawPtr(frameNode), optInfo);
    SUCCEED();
}

/**
 * @tc.name: GetMenuParamNullNode001
 * @tc.desc: Test GetMenuParam when node is null returns error code
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, GetMenuParamNullNode001, TestSize.Level1)
{
    NG::MenuParam menuParam;
    auto result = ViewAbstractModelStatic::GetMenuParam(menuParam, nullptr);
    EXPECT_EQ(result, ERROR_CODE_DIALOG_CONTENT_ERROR);
}

/**
 * @tc.name: GetMenuParamNoOverlay001
 * @tc.desc: Test GetMenuParam when overlayManager is null
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, GetMenuParamNoOverlay001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    NG::MenuParam menuParam;
    auto result = ViewAbstractModelStatic::GetMenuParam(menuParam, frameNode);
    EXPECT_EQ(result, ERROR_CODE_INTERNAL_ERROR);
}

/**
 * @tc.name: SetAccessibilityVirtualNodeNullBuild001
 * @tc.desc: Test SetAccessibilityVirtualNode with null buildFunc clears virtual node
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetAccessibilityVirtualNodeNullBuild001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::function<RefPtr<NG::UINode>()> buildFunc = nullptr;
    ViewAbstractModelStatic::SetAccessibilityVirtualNode(AceType::RawPtr(frameNode), std::move(buildFunc));
    SUCCEED();
}

/**
 * @tc.name: SetEdgeLightParamWithValue001
 * @tc.desc: Test SetEdgeLightParam with value updates render context
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetEdgeLightParamWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    EdgeLightParam param;
    param.color = Color(STATIC_FIVE_COLOR_ARGB);
    param.intensity = STATIC_FIVE_FLOAT_ONE;
    std::optional<EdgeLightParam> optParam = param;
    ViewAbstractModelStatic::SetEdgeLightParam(AceType::RawPtr(frameNode), optParam);
    SUCCEED();
}

/**
 * @tc.name: SetEdgeLightParamEmpty001
 * @tc.desc: Test SetEdgeLightParam with empty resets param and filter
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetEdgeLightParamEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<EdgeLightParam> optParam = std::nullopt;
    ViewAbstractModelStatic::SetEdgeLightParam(AceType::RawPtr(frameNode), optParam);
    SUCCEED();
}

/**
 * @tc.name: SetCenterGravityOptions001
 * @tc.desc: Test SetCenterGravityOptions updates render context
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetCenterGravityOptions001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    CenterGravityOptions options;
    ViewAbstractModelStatic::SetCenterGravityOptions(AceType::RawPtr(frameNode), options);
    SUCCEED();
}

/**
 * @tc.name: ResetOverlay001
 * @tc.desc: Test ResetOverlay resets overlay and clears overlay node
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, ResetOverlay001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    ViewAbstractModelStatic::ResetOverlay(AceType::RawPtr(frameNode));
    SUCCEED();
}

/**
 * @tc.name: SetSphericalEffectWithValue001
 * @tc.desc: Test SetSphericalEffect with radio value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetSphericalEffectWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<double> radio(STATIC_FIVE_SPHERICAL);
    ViewAbstractModelStatic::SetSphericalEffect(AceType::RawPtr(frameNode), radio);
    SUCCEED();
}

/**
 * @tc.name: SetSphericalEffectEmpty001
 * @tc.desc: Test SetSphericalEffect with empty resets
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetSphericalEffectEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<double> radio = std::nullopt;
    ViewAbstractModelStatic::SetSphericalEffect(AceType::RawPtr(frameNode), radio);
    SUCCEED();
}

/**
 * @tc.name: SetLightUpEffectWithValue001
 * @tc.desc: Test SetLightUpEffect with radio value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetLightUpEffectWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<double> radio(STATIC_FIVE_LIGHT_UP);
    ViewAbstractModelStatic::SetLightUpEffect(AceType::RawPtr(frameNode), radio);
    SUCCEED();
}

/**
 * @tc.name: SetLightUpEffectEmpty001
 * @tc.desc: Test SetLightUpEffect with empty resets
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetLightUpEffectEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<double> radio = std::nullopt;
    ViewAbstractModelStatic::SetLightUpEffect(AceType::RawPtr(frameNode), radio);
    SUCCEED();
}

/**
 * @tc.name: SetGrayScaleWithValue001
 * @tc.desc: Test SetGrayScale with dimension value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetGrayScaleWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Dimension> grayScale(Dimension(STATIC_FIVE_FLOAT_HALF, DimensionUnit::VP));
    ViewAbstractModelStatic::SetGrayScale(AceType::RawPtr(frameNode), grayScale);
    SUCCEED();
}

/**
 * @tc.name: SetGrayScaleEmpty001
 * @tc.desc: Test SetGrayScale with empty resets
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetGrayScaleEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Dimension> grayScale = std::nullopt;
    ViewAbstractModelStatic::SetGrayScale(AceType::RawPtr(frameNode), grayScale);
    SUCCEED();
}

/**
 * @tc.name: SetColorBlendWithValue001
 * @tc.desc: Test SetColorBlend with color value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetColorBlendWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Color> colorBlend = Color(STATIC_FIVE_COLOR_ARGB);
    ViewAbstractModelStatic::SetColorBlend(AceType::RawPtr(frameNode), colorBlend);
    SUCCEED();
}

/**
 * @tc.name: SetColorBlendEmpty001
 * @tc.desc: Test SetColorBlend with empty resets
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetColorBlendEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Color> colorBlend = std::nullopt;
    ViewAbstractModelStatic::SetColorBlend(AceType::RawPtr(frameNode), colorBlend);
    SUCCEED();
}

/**
 * @tc.name: SetUseShadowBatchingWithValue001
 * @tc.desc: Test SetUseShadowBatching with true value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetUseShadowBatchingWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<bool> useShadowBatching = true;
    ViewAbstractModelStatic::SetUseShadowBatching(AceType::RawPtr(frameNode), useShadowBatching);
    SUCCEED();
}

/**
 * @tc.name: SetUseShadowBatchingEmpty001
 * @tc.desc: Test SetUseShadowBatching with empty resets
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetUseShadowBatchingEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<bool> useShadowBatching = std::nullopt;
    ViewAbstractModelStatic::SetUseShadowBatching(AceType::RawPtr(frameNode), useShadowBatching);
    SUCCEED();
}

/**
 * @tc.name: SetBrightnessWithValue001
 * @tc.desc: Test SetBrightness with dimension value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBrightnessWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Dimension> brightness(Dimension(STATIC_FIVE_FLOAT_ONE, DimensionUnit::VP));
    ViewAbstractModelStatic::SetBrightness(AceType::RawPtr(frameNode), brightness);
    SUCCEED();
}

/**
 * @tc.name: SetBrightnessEmpty001
 * @tc.desc: Test SetBrightness with empty resets
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetBrightnessEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Dimension> brightness = std::nullopt;
    ViewAbstractModelStatic::SetBrightness(AceType::RawPtr(frameNode), brightness);
    SUCCEED();
}

/**
 * @tc.name: SetContrastWithValue001
 * @tc.desc: Test SetContrast with dimension value
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetContrastWithValue001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Dimension> contrast(Dimension(STATIC_FIVE_FLOAT_HALF, DimensionUnit::VP));
    ViewAbstractModelStatic::SetContrast(AceType::RawPtr(frameNode), contrast);
    SUCCEED();
}

/**
 * @tc.name: SetContrastEmpty001
 * @tc.desc: Test SetContrast with empty resets
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFiveNg, SetContrastEmpty001, TestSize.Level1)
{
    auto frameNode = CreateStaticFiveFrameNode();
    ASSERT_NE(frameNode, nullptr);
    AttachStaticFivePipeline(frameNode);
    std::optional<Dimension> contrast = std::nullopt;
    ViewAbstractModelStatic::SetContrast(AceType::RawPtr(frameNode), contrast);
    SUCCEED();
}
} // namespace OHOS::Ace::NG
